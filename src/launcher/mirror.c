/* mirror.h. What the copy has done is kept in the data folder's
 * saves-receipts.txt, device-local and never exported: the hashes of the
 * last files this device wrote out (wrote HASH), and for each place
 * (folder ANSWERED ALLOWS COPIED_AT SCOPE) the file the player answered
 * there, whether that answer lets the copy write over it, and the time of
 * the last copy. A look at the place reads its file into memory and
 * writes nothing. The title and SAVES look at it on the game's thread, the
 * player waiting for it; the copy, made as the player walks on, reads,
 * packs and writes on a thread of its own (save_work.h). */
#include "mirror.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <SDL.h>

#include "game.h"
#include "pick.h"
#include "platform.h"
#include "save_queue.h"
#include "save_work.h"

#define REST_MS 3000      /* the saves untouched this long: a checkpoint's files all written */
#define WROTE_KEPT 8
#define PLACES_KEPT 4
#define RECEIPTS "saves-receipts.txt"

typedef struct {
	char scope[1024];
	uint32_t answered;   /* the file answered there (0 none) */
	bool allows;         /* ... and the copy may write over it */
	uint64_t copied_at;
} Place;

static struct {
	char dir[512];       /* the data folder they were read from */
	uint32_t wrote[WROTE_KEPT];
	Place places[PLACES_KEPT];
	int count;
} rec;

/* the place's file, by its size and time: where the system can tell them
 * without reading it (a phone's provider cannot, and it is read once a
 * start) */
typedef struct {
	bool there;
	uint64_t size;
	int64_t mtime;
} Seen;

/* what a look found: no file, this device's own (one it wrote or may
 * write over, or one with the very saves here), another device's, or one
 * that cannot be read */
typedef enum { LOOK_FREE, LOOK_OURS, LOOK_HELD, LOOK_UNREAD } Verdict;
typedef struct {
	Verdict verdict;
	Seen seen;
	uint8_t *bytes;     /* another device's file */
	size_t n;
	uint32_t hash;
	bool saves;         /* ... which holds saves, */
	uint32_t saves_hash;   /* ... these (BackupInfo.hash) */
} Look;

static bool looked, found_shown, place_taken;
static Verdict verdict;
static char place[1024], scope[1024];
static uint8_t *found;
static size_t found_n;
static uint32_t found_hash;
static Seen seen;

static bool dirty, failed;
static uint32_t written_at, put_hash;
static BackupInfo local;
static bool local_read, local_have;

static uint32_t fnv(const uint8_t *b, size_t n) {
	uint32_t h = 2166136261u;
	for (size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 16777619u;
	return h;
}

/* ---- the receipts ---- */

static void receipts_load(void) {
	if (!strcmp(rec.dir, g_data_dir)) return;
	memset(&rec, 0, sizeof rec);
	snprintf(rec.dir, sizeof rec.dir, "%s", g_data_dir);
	char path[600], line[1200];
	snprintf(path, sizeof path, "%s/%s", g_data_dir, RECEIPTS);
	FILE *f = fopen(path, "r");
	if (!f) return;
	int w = 0;
	while (fgets(line, sizeof line, f)) {
		line[strcspn(line, "\r\n")] = 0;
		unsigned hash, allows;
		unsigned long long at;
		int at_scope = 0;
		if (sscanf(line, "wrote %x", &hash) == 1 && w < WROTE_KEPT) rec.wrote[w++] = hash;
		else if (sscanf(line, "folder %x %u %llu %n", &hash, &allows, &at, &at_scope) == 3 && at_scope && rec.count < PLACES_KEPT) {
			Place *p = &rec.places[rec.count++];
			snprintf(p->scope, sizeof p->scope, "%s", line + at_scope);
			p->answered = hash;
			p->allows = allows != 0;
			p->copied_at = at;
		}
	}
	fclose(f);
}

static void receipts_save(void) {
	char path[600], text[6000];
	size_t used = 0;
	for (int i = 0; i < WROTE_KEPT && rec.wrote[i]; ++i)
		used += (size_t)snprintf(text + used, sizeof text - used, "wrote %08x\n", (unsigned)rec.wrote[i]);
	for (int i = 0; i < rec.count && used < sizeof text; ++i) {
		const Place *p = &rec.places[i];
		used += (size_t)snprintf(text + used, sizeof text - used, "folder %08x %d %llu %s\n", (unsigned)p->answered, p->allows ? 1 : 0,
			(unsigned long long)p->copied_at, p->scope);
	}
	if (used >= sizeof text) return;
	snprintf(path, sizeof path, "%s/%s", g_data_dir, RECEIPTS);
	/* (off the frame, as the saves are written: save_queue.h) */
	uint8_t *bytes = malloc(used + 1);
	if (bytes) memcpy(bytes, text, used);
	if (bytes && save_queue_file(path, bytes, used)) return;
	free(bytes);
	/* (no platform_persist where it would note a change of the saves: the
	 * browser's, which keeps its files only when told) */
	if (backup_write_file(path, (const uint8_t *)text, used) && !(pick_saves_capabilities() & SAVES_CAN_AUTO)) platform_persist();
}

/* the place's own entry, made (first, the oldest gone) where `make` */
static Place *place_entry(bool make) {
	receipts_load();
	if (!scope[0] || strpbrk(scope, "\r\n")) return NULL;
	for (int i = 0; i < rec.count; ++i)
		if (!strcmp(rec.places[i].scope, scope)) return &rec.places[i];
	if (!make) return NULL;
	if (rec.count == PLACES_KEPT) --rec.count;
	memmove(&rec.places[1], &rec.places[0], (size_t)rec.count * sizeof *rec.places);
	++rec.count;
	memset(&rec.places[0], 0, sizeof *rec.places);
	snprintf(rec.places[0].scope, sizeof rec.places[0].scope, "%s", scope);
	return &rec.places[0];
}

/* A file written out by this device, by its hash: false where it is on
 * the list already */
static bool wrote_file(uint32_t hash) {
	receipts_load();
	for (int i = 0; i < WROTE_KEPT; ++i) if (rec.wrote[i] == hash) return false;
	memmove(&rec.wrote[1], &rec.wrote[0], (WROTE_KEPT - 1) * sizeof *rec.wrote);
	rec.wrote[0] = hash;
	return true;
}

/* (SAVES' sync, mirror_follow) */
static const MirrorFollow *follow;

void mirror_follow(const MirrorFollow *f) { follow = f; }

void mirror_wrote(const uint8_t *bytes, size_t n) {
	save_work_wait();
	if (wrote_file(fnv(bytes, n))) receipts_save();
}

/* ---- the local saves ---- */

bool mirror_local(BackupInfo *info) {
	if (!local_read) {
		local_have = backup_local_info(g_data_dir, &local);
		local_read = true;
	}
	*info = local;
	return local_have;
}

/* ---- the look at the place ---- */

static void forget_found(void) {
	free(found);
	found = NULL;
	found_n = 0;
	found_hash = 0;
}

static void take_place(void) {
	if (!pick_saves_place(place, sizeof place)) place[0] = 0;
	if (!pick_saves_scope(scope, sizeof scope)) scope[0] = 0;
	place_taken = true;
}

static Seen place_seen(void) {
	Seen now = { 0 };
	now.there = pick_saves_stat(&now.size, &now.mtime);
	return now;
}

/* (the file as the last look saw it) */
static bool unchanged(void) {
	Seen now = place_seen();
	return now.there == seen.there && (!now.there || (now.size == seen.size && now.mtime == seen.mtime));
}

/* The files that are this device's own, by their hashes: a copy of the
 * receipts, as a look may run off the game's thread */
typedef struct {
	uint32_t wrote[WROTE_KEPT];
	uint32_t leave;   /* the one answered with leave to write over it, 0 none */
} Own;

static Own own_files(void) {
	Own o = { .leave = 0 };
	const Place *p = place_entry(false);
	memcpy(o.wrote, rec.wrote, sizeof o.wrote);
	if (p && p->allows) o.leave = p->answered;
	return o;
}

/* The place's file read and told apart. Touches nothing of this file's. */
static Look read_place(const Own *own) {
	Look l = { .verdict = LOOK_FREE, .seen = place_seen() };
	int r = pick_saves_read(&l.bytes, &l.n);
	if (r <= 0) {
		if (r < 0) l.verdict = LOOK_UNREAD;
		return l;
	}
	l.hash = fnv(l.bytes, l.n);
	bool ours = own->leave && l.hash == own->leave;
	for (int i = 0; i < WROTE_KEPT; ++i) ours |= own->wrote[i] == l.hash;
	l.verdict = ours ? LOOK_OURS : LOOK_HELD;
	if (ours) {
		free(l.bytes);
		l.bytes = NULL;
		return l;
	}
	BackupInfo info;
	l.saves = backup_info(l.bytes, l.n, &info);
	if (l.saves) l.saves_hash = info.hash;
	return l;
}

/* (another's file, but with the very saves here, `here` their hash) */
static bool same_saves(Look *l, uint32_t here) {
	if (l->verdict != LOOK_HELD || !l->saves || l->saves_hash != here) return false;
	l->verdict = LOOK_OURS;
	free(l->bytes);
	l->bytes = NULL;
	return true;
}

/* A look's finding taken in */
static void take_look(const Look *l) {
	looked = true;
	forget_found();
	found_shown = false;
	verdict = l->verdict;
	seen = l->seen;
	if (verdict != LOOK_HELD) return;
	found = l->bytes;
	found_n = l->n;
	found_hash = l->hash;
	const Place *p = place_entry(false);
	found_shown = p && p->answered == found_hash;
}

static void look(void) {
	save_work_wait();   /* (a copy under way writes that very file) */
	if (pick_busy() || pick_saves_busy()) return;   /* (once the picker is done) */
	char was[sizeof scope];
	snprintf(was, sizeof was, "%s", scope);
	take_place();
	if (looked && !strcmp(was, scope) && unchanged()) return;
	save_queue_wait();   /* (the saves as the game last wrote them) */
	Look l = { .verdict = LOOK_FREE };
	if (place[0]) {
		Own own = own_files();
		l = read_place(&own);
	}
	BackupInfo here;
	/* (the same saves: no copy of them again) */
	if (l.verdict == LOOK_HELD && l.saves && mirror_local(&here) && same_saves(&l, here.hash)) put_hash = here.hash;
	take_look(&l);
}

void mirror_rescan(void) {
	save_work_wait();
	looked = false;
	if (follow) follow->rescan();
}

void mirror_new_folder(void) {
	save_work_wait();
	looked = false;
	failed = false;
	put_hash = 0;
	take_place();
	if (dirty || pick_saves_auto_enabled()) {
		dirty = true;
		written_at = SDL_GetTicks() - REST_MS;
	}
}

void mirror_look(void) { look(); }

bool mirror_incoming(void) {
	/* (the copy off: its place compared only when the player asks, IMPORT) */
	if (!pick_saves_auto_enabled()) return false;
	if (!looked) look();
	if (!found || found_shown) return false;
	found_shown = true;
	return true;
}

bool mirror_held(const uint8_t **bytes, size_t *n) {
	if (!found) return false;
	*bytes = found;
	*n = found_n;
	return true;
}

void mirror_answer(bool allows) {
	if (!found) return;
	Place *p = place_entry(true);
	if (p) {
		p->answered = found_hash;
		p->allows = allows;
		receipts_save();
	}
	found_shown = true;
	if (!allows) return;
	/* (the copy writes over it at this device's next save, not at once) */
	forget_found();
	verdict = LOOK_OURS;
	put_hash = 0;
}

/* ---- the copy ---- */

void mirror_status(MirrorStatus *out) {
	memset(out, 0, sizeof *out);
	if (!place_taken) take_place();
	snprintf(out->place, sizeof out->place, "%s", place);
	if (!pick_saves_auto_enabled()) return;
	const Place *p = place_entry(false);
	if (p) out->copied_at = p->copied_at;
	if (verdict == LOOK_UNREAD) out->state = MIRROR_UNREAD;
	else if (verdict == LOOK_HELD) out->state = MIRROR_HELD;
	else if (failed) out->state = MIRROR_FAILED;
	else out->state = out->copied_at ? MIRROR_COPIED : MIRROR_WAITING;
}

/* One copy: what the game's thread knows as it begins, and what came of
 * it. Between the two it is the work's alone (save_work.h). */
static struct {
	char dir[512];
	bool look;            /* the place's file read first: a start's or a resume's first copy, or a file changed since */
	Own own;
	uint32_t last;        /* the saves last copied: the same ones are not copied again */
	Look at;
	bool put, ok;
	uint32_t saves, file;   /* the hashes of the saves and of the file written */
	Seen seen;
} copy;

static void copy_work(void *unused) {
	(void)unused;
	size_t n = 0;
	uint8_t *b = backup_pack_still(copy.dir, 0, &n);
	save_queue_go();
	BackupInfo info;
	bool have = b && backup_info(b, n, &info);
	if (copy.look) {
		copy.at = read_place(&copy.own);
		if (have && same_saves(&copy.at, info.hash)) copy.last = info.hash;
		have = have && (copy.at.verdict == LOOK_FREE || copy.at.verdict == LOOK_OURS);
	}
	if (have) copy.saves = info.hash;
	copy.put = have && info.hash != copy.last;
	if (copy.put) {
		copy.ok = pick_saves_put(b, n);
		copy.file = fnv(b, n);
		copy.seen = place_seen();
	}
	free(b);
}

static void copy_done(void *unused) {
	(void)unused;
	if (copy.look) {
		take_look(&copy.at);
		put_hash = copy.last;
		/* (held: due still, for the player's answer) */
		if (verdict == LOOK_HELD || verdict == LOOK_UNREAD) dirty = true;
	}
	if (!copy.put) return;
	failed = !copy.ok;
	if (failed) {
		fprintf(stderr, "saves: the copy in %s could not be written\n", place);
		return;
	}
	put_hash = copy.saves;
	wrote_file(copy.file);
	Place *p = place_entry(true);
	time_t now = time(NULL);
	if (p) p->copied_at = now > 0 ? (uint64_t)now : 1;
	receipts_save();
	verdict = LOOK_OURS;
	seen = copy.seen;
}

/* The copy begun, where one is due and none holds it */
static void put(void) {
	if (!dirty || pick_busy() || pick_saves_busy() || !pick_saves_auto_enabled()) return;
	/* (the place looked at once a start; a desktop's file looked at again
	 * where it changed since) */
	bool again = !looked || !unchanged();
	if (again) take_place();
	else if (verdict == LOOK_HELD || verdict == LOOK_UNREAD) return;
	if (!place[0]) {
		take_look(&(Look){ .verdict = LOOK_FREE });
		return;
	}
	memset(&copy, 0, sizeof copy);
	snprintf(copy.dir, sizeof copy.dir, "%s", g_data_dir);
	copy.look = again;
	copy.own = own_files();
	copy.last = put_hash;
	dirty = false;
	save_work_start(copy_work, copy_done, NULL);
}

void mirror_note(void) {
	local_read = false;
	dirty = true;
	written_at = SDL_GetTicks();
	if (follow) follow->note();
}

/* (no copy while the last look holds it; a look due again, after a resume
 * or a folder chosen, is put()'s to make) */
void mirror_tick(void) {
	save_work_tick();
	bool held = looked && (verdict == LOOK_HELD || verdict == LOOK_UNREAD);
	if (dirty && !held && SDL_GetTicks() - written_at >= REST_MS && save_work_free()) put();
	if (follow) follow->tick();
}

void mirror_flush(void) {
	save_work_wait();
	put();
	save_work_wait();
	if (follow) follow->flush();
	save_queue_wait();   /* (the receipts) */
}
