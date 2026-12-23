/* saves_cloud.h. The link carries (src/online/cloud.c); here is when, and
 * what a pull's saves become: taken in silently where this system has not
 * moved on since it was last in step (an import as IMPORT's, UNDO IMPORT
 * after it), compared where both moved on. Nothing here writes the saves
 * but through backup_restore. */
#include "saves_cloud.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "backup.h"
#include "cloud_link.h"
#include "game.h"
#include "mirror.h"
#include "rom.h"
#include "save_queue.h"
#include "save_work.h"
#include "saves.h"
#include "saves_actions.h"
#include "saves_code.h"
#include "saves_state.h"
#include "saves_text.h"

#define REST_MS 3000      /* a push this long after the saves were last written (mirror.c's rest) */
#define SETTLE_MS 6000    /* the start's pull waited for at most */
#define CLOSE_MS 4000     /* a push as the game closes waited for at most */
#define NOTE_FRAMES 330   /* the title's note shown */

static struct {
	bool pull_due;        /* a pull as soon as the title or SAVES is up */
	bool settling;        /* the start's pull under way */
	uint32_t settle_since;
	bool dirty;           /* the saves written since the last push looked */
	uint32_t written_at;
	uint32_t ends_seen;   /* the link's exchanges ended, as handled */
	uint32_t compare_gen; /* the slot's generation the comparison shows */
	char note[160];
	int note_frame;       /* frames the note has been up; -1 none */
} K = { .note_frame = -1 };

/* (the link as the last frame's update found it: the picture's and the
 * buttons') */
static CloudState shown;

/* (home's CLOUD page, its cursor on its first line, as the link stands now) */
static void focus_first(void) {
	if (cloud_link()) cloud_link()->state(&shown);
	saves_home_page(SAVES_PAGE_CLOUD);
}

static void note(const char *text) {
	snprintf(K.note, sizeof K.note, "%s", text);
	K.note_frame = 0;
}

/* (the 3DS's heap: no pack and seal in a run, only at the title and as it closes) */
static bool may_push_now(void) {
#ifdef __3DS__
	return scene_current() != &scene_emu;
#else
	return true;
#endif
}

/* These saves packed for a push, off the frame (save_work.h), ... */
static struct {
	char dir[512];
	uint8_t *bytes;
	size_t n;
	uint32_t hash;
} packed;

static void pack_work(void *unused) {
	(void)unused;
	BackupInfo info;
	packed.bytes = backup_pack_still(packed.dir, 0, &packed.n);
	save_queue_go();
	if (packed.bytes && backup_info(packed.bytes, packed.n, &info)) {
		packed.hash = info.hash;
		return;
	}
	free(packed.bytes);
	packed.bytes = NULL;
}

/* ... and pushed where they are not the ones the slot has. Saves written
 * since the pack began outdate it, a pull taken in above all: from the
 * slot's new generation the old saves would be kept over the pulled ones.
 * Theirs follows once they rest. */
static void pack_done(void *unused) {
	(void)unused;
	const CloudLink *c = cloud_link();
	uint8_t *bytes = packed.bytes;
	packed.bytes = NULL;
	if (!c || !bytes || K.dirty) { free(bytes); return; }
	CloudState s;
	c->state(&s);
	if (!s.linked || (s.generation && packed.hash == s.hash)) { free(bytes); return; }
	c->push(bytes, packed.n, s.generation, packed.hash);
}

/* (saves here, and not the ones the slot has) */
static bool push_due(const CloudState *s) {
	BackupInfo info;
	return mirror_local(&info) && !(s->generation && info.hash == s->hash);
}

static void push_begin(void) {
	K.dirty = false;
	snprintf(packed.dir, sizeof packed.dir, "%s", g_data_dir);
	save_work_start(pack_work, pack_done, NULL);
}

/* ---- the saves' writes (mirror.h's hooks: every scene) ---- */

static void written(void) {
	K.dirty = true;
	K.written_at = SDL_GetTicks();
}

static void each_frame(void) {
	const CloudLink *c = cloud_link();
	if (!c) return;
	CloudState s;
	c->state(&s);
	/* (a push after another system's waits for the pull at the title) */
	if (!s.linked || !K.dirty || s.trouble == CLOUD_CONFLICT || SDL_GetTicks() - K.written_at < REST_MS || !may_push_now()) return;
	if (save_work_free()) push_begin();
}

static void closing(void) {
	const CloudLink *c = cloud_link();
	if (!c) return;
	CloudState s;
	c->state(&s);
	if (!s.linked || s.trouble == CLOUD_CONFLICT) return;
	K.dirty = false;
	/* (iOS asks at every turn of its loop in the background: packed only
	 * where a push is due) */
	if (push_due(&s)) {
		push_begin();
		save_work_wait();
	}
	c->wait(CLOSE_MS);
}

static void came_back(void) { K.pull_due = true; }

static const MirrorFollow FOLLOW = { written, each_frame, closing, came_back };

void saves_cloud_start(void) {
	if (!cloud_link()) return;
	mirror_follow(&FOLLOW);
	K.pull_due = true;
}

/* ---- a pull's saves ---- */

/* Taken in where this system has not moved on: an import, the receipt the
 * slot's generation, the title shown again with them */
static void take_in(uint8_t *bytes, size_t n, uint32_t generation, const BackupInfo *cloud) {
	const CloudLink *c = cloud_link();
	BackupStatus status = backup_check(cloud, xrom_loaded(XROM_BN5_DS_US));
	if (status == BACKUP_OK) status = backup_restore(g_data_dir, bytes, n, xrom_loaded(XROM_BN5_DS_US));
	free(bytes);
	char text[160];
	if (status != BACKUP_OK) {
		saves_cloud_refused(status, cloud, text, sizeof text);
		note(text);
		return;
	}
	saves_reload();
	BackupInfo here;
	c->synced(generation, mirror_local(&here) ? here.hash : 0);
	saves_cloud_from(cloud, text, sizeof text);
	note(text);
	if (scene_current() == &scene_title) scene_set(&scene_title);
}

static void pulled(const CloudState *s) {
	const CloudLink *c = cloud_link();
	size_t n = 0;
	uint32_t generation = 0;
	uint8_t *bytes = c->take_pulled(&n, &generation);
	BackupInfo cloud, here;
	if (!bytes || !backup_info(bytes, n, &cloud)) {
		free(bytes);
		char text[160];
		saves_cloud_titled(CLOUD_DAMAGED, text, sizeof text);
		note(text);
		return;
	}
	bool have = mirror_local(&here);
	if (have && here.hash == cloud.hash) {
		free(bytes);
		c->synced(generation, here.hash);
		return;
	}
	/* (this system moved on since it was last in step: both did) */
	bool moved = have && !(s->generation && here.hash == s->hash);
	if (!moved) { take_in(bytes, n, generation, &cloud); return; }
	K.compare_gen = generation;
	saves_compare_cloud(bytes, n);
}

/* An exchange ended: what it left to do */
static void ended(const CloudState *s) {
	const CloudLink *c = cloud_link();
	switch (s->trouble) {
	case CLOUD_FINE: return;
	case CLOUD_CONFLICT: c->pull(); return;
	case CLOUD_GONE:
	case CLOUD_DENIED: c->unlink(); break;
	default: break;
	}
	char text[160];
	saves_cloud_titled(s->trouble, text, sizeof text);
	note(text);
}

void saves_cloud_tick(void) {
	const CloudLink *c = cloud_link();
	if (K.note_frame >= 0 && ++K.note_frame > NOTE_FRAMES) K.note_frame = -1;
	if (!c) return;
	CloudState s;
	c->state(&s);
	shown = s;
	if (!s.linked) {
		K.settling = false;
		return;
	}
	uint32_t now = SDL_GetTicks();
	if (K.pull_due && s.doing == CLOUD_IDLE) {
		K.pull_due = false;
		K.settling = c->pull();
		K.settle_since = now;
		return;
	}
	if (K.settling && (s.doing == CLOUD_IDLE || now - K.settle_since > SETTLE_MS)) K.settling = false;
	if (s.ends != K.ends_seen && s.doing == CLOUD_IDLE) {
		K.ends_seen = s.ends;
		ended(&s);
	}
	if (s.pulled && !SV.busy && SV.view != SAVES_COMPARE) pulled(&s);
}

bool saves_cloud_settling(void) { return K.settling; }

bool saves_cloud_note(char *out, size_t n, int *t, int *len) {
	*len = NOTE_FRAMES;
	if (K.settling) {
		snprintf(out, n, "%s", saves_cloud_syncing());
		*t = NOTE_FRAMES / 2;
		return true;
	}
	if (K.note_frame < 0) return false;
	snprintf(out, n, "%s", K.note);
	*t = K.note_frame;
	return true;
}

/* ---- SAVES' buttons ---- */

bool saves_cloud_here(void) { return cloud_link() != NULL; }

void saves_cloud_look(void) {
	if (cloud_link()) cloud_link()->state(&shown);
}

bool saves_cloud_needs_you(void) {
	return shown.linked && (shown.trouble == CLOUD_CONFLICT || shown.trouble == CLOUD_DAMAGED || shown.trouble == CLOUD_TOO_BIG);
}

int saves_cloud_actions(int *out) {
	int n = 0;
	if (shown.linked) {
		out[n++] = SAVES_ADD;
		out[n++] = SAVES_UNLINK;
		out[n++] = SAVES_DELETE;
	} else {
		if (SV.have) out[n++] = SAVES_TURN_ON;
		out[n++] = SAVES_LINK;
	}
	return n;
}

void saves_cloud_line(char *out, size_t n) { saves_cloud_status(&shown, out, n); }

static void turn_on(void) {
	const CloudLink *c = cloud_link();
	if (!c->create()) return;
	push_begin();
	save_work_wait();   /* (the player pressed for it) */
	SV.said[0] = 0;   /* (the line says the sending, then that they are in step) */
}

static void add_system(void) {
	size_t n = 0;
	uint8_t *bytes = cloud_link()->link_bytes(&n);
	saves_code_send_link(bytes, n);
}

/* (where the cloud is moving saves, Unlink and Delete wait for it) */
static bool syncing(void) {
	if (shown.doing == CLOUD_IDLE) return false;
	snprintf(SV.said, sizeof SV.said, "%s", saves_cloud_waiting());
	return true;
}

bool saves_cloud_press(int action) {
	const CloudLink *c = cloud_link();
	if (!c) return false;
	switch (action) {
	case SAVES_TURN_ON:
		turn_on();
		SV.page_focus[SAVES_PAGE_CLOUD] = SAVES_ADD;
		break;
	case SAVES_LINK:
		saves_code_press(SAVES_RECEIVE);
		SV.linking = true;
		return true;
	case SAVES_ADD: add_system(); return true;
	case SAVES_UNLINK:
	case SAVES_DELETE:
		if (syncing()) return true;
		if (action == SAVES_DELETE) c->drop();
		else c->unlink();
		snprintf(SV.said, sizeof SV.said, "%s", action == SAVES_DELETE ? saves_cloud_deleted() : saves_cloud_unlinked());
		SV.page_focus[SAVES_PAGE_CLOUD] = SAVES_LINK;
		break;
	default: return false;
	}
	focus_first();
	return true;
}

bool saves_cloud_join(const uint8_t *bytes, size_t n) {
	const CloudLink *c = cloud_link();
	if (!c || !c->join(bytes, n)) return false;
	K.pull_due = true;
	SV.said[0] = 0;   /* (the line says the syncing) */
	focus_first();
	return true;
}

void saves_cloud_answered(bool took) {
	const CloudLink *c = cloud_link();
	if (!c) return;
	BackupInfo here;
	bool have = mirror_local(&here);
	if (took) {
		c->synced(K.compare_gen, have ? here.hash : 0);
		return;
	}
	/* (KEEP THESE: this system's saves over the slot's, made from the
	 * generation the comparison showed) */
	size_t n = 0;
	uint8_t *bytes = have ? backup_pack(g_data_dir, 0, &n) : NULL;
	if (bytes) c->push(bytes, n, K.compare_gen, here.hash);
}

void saves_cloud_describe(FILE *f) {
	static const char *const doings[] = { "idle", "pulling", "pushing", "dropping" };
	static const char *const troubles[] = { "fine", "unreached", "busy", "gone", "denied", "off", "conflict", "damaged", "toobig", "nomemory" };
	CloudState s;
	if (!cloud_link()) return;
	cloud_link()->state(&s);
	if (!s.linked) return;
	fprintf(f, "cloud %s\ncloudtrouble %s\ncloudgen %u\ncloudends %u\n", doings[s.doing], troubles[s.trouble], (unsigned)s.generation, (unsigned)s.ends);
}
