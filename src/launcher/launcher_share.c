/* launcher_share.h. The search and the copy themselves are rom_share.h's;
 * here is what a ROM is: which are lacked, their sizes, the check a file
 * passes before it is kept (launcher_roms.c), and which files go out.
 *
 * Headless games neither search nor share, unless CYBERWORLD_SHARE_LOCAL
 * names a port: then on this machine's loopback alone (the scenarios), and
 * PORT:NAME as that name (two games of one machine, a picture). */
#include "launcher_share.h"

#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "game.h"
#include "launcher_roms.h"
#include "launcher_share_text.h"
#include "platform.h"
#include "rom.h"
#include "rom_file.h"
#include "settings_line.h"

_Static_assert(SHARE_SLOTS == SLOTS, "a place in the copy for each cartridge");

/* ---- where ---- */

static int local_port(void) {
	static int port = -1;
	if (port < 0) {
		const char *v = getenv("CYBERWORLD_SHARE_LOCAL");
		port = v ? atoi(v) & 0xFFFF : 0;
	}
	return port;
}

static bool wanted_here(void) { return CW_SHARE && (!P.headless || local_port()); }
static uint16_t the_port(void) { return (uint16_t)(local_port() ? local_port() : SHARE_PORT); }

/* This device's name, as others see it */
static const char *own_name(void) {
	static char name[SHARE_NAME];
	if (!name[0]) {
		char raw[256] = "";
		const char *test = getenv("CYBERWORLD_SHARE_LOCAL"), *given = test ? strchr(test, ':') : NULL;
		if (given) snprintf(raw, sizeof raw, "%s", given + 1);
#if CW_SHARE
		else share_host_name(raw, sizeof raw);
#endif
		share_name_clean(raw, sizeof raw, name);
	}
	return name;
}

/* ---- a copy to this device ---- */

static CopyView view = { .slot = -1 };
static unsigned landed;        /* the copy's ROMs said to have landed */
static char keep_dir[600];

const CopyView *copy_view(void) { return &view; }
bool copy_busy(void) { return view.state >= COPY_ASKING; }

/* (on the copy's thread) */
static ShareKept keep(int slot, const uint8_t *data, size_t n) { return roms_keep_sent(slot, data, n, keep_dir); }

static void look_for_host(void) {
	SharePeer host;
	view = (CopyView){ .slot = -1 };
	if (!roms_missing()) { share_search_stop(); return; }
	share_search(the_port(), local_port() != 0);
	if (!share_found(&host)) return;
	view.state = COPY_OFFERED;
	snprintf(view.name, sizeof view.name, "%s", host.name);
}

CopyNews copy_tick(char *msg, size_t n) {
	msg[0] = 0;
	if (!wanted_here()) return COPY_NOTHING;
	ShareTake take = share_take();
	if (take.state == TAKE_IDLE) { look_for_host(); return COPY_NOTHING; }
	view.state = take.state == TAKE_ASKING ? COPY_ASKING : COPY_COMING;
	view.slot = take.slot;
	view.part = take.part;
	view.percent = take.percent;
	/* (each ROM in as it lands, the last one before the end is said) */
	if (take.kept & ~landed) { landed = take.kept; return COPY_LANDED; }
	/* (the host's player thinking it over: still there to be asked again after a no) */
	if (take.state == TAKE_ASKING) share_search(the_port(), local_port() != 0);
	if (take.state < TAKE_DONE) return COPY_NOTHING;
	share_take_end();
	copy_end_text(take.state, take.from.name, msg, n);
	look_for_host();
	return COPY_ENDED;
}

bool copy_start(const char *rom_dir) {
	SharePeer host;
	if (copy_busy() || !share_found(&host)) return false;
	uint32_t sizes[SHARE_SLOTS];
	for (int s = 0; s < SLOTS; ++s) sizes[s] = roms_have(s) ? 0 : (uint32_t)roms_file_size(s);
	snprintf(keep_dir, sizeof keep_dir, "%s", rom_dir);
	landed = 0;
	if (!share_take_start(&host, own_name(), sizes, keep)) return false;
	view.state = COPY_ASKING;
	return true;
}

void copy_cancel(void) { if (copy_busy()) share_take_cancel(); }

void copy_note(char *out, size_t n) {
	if (view.state == COPY_ASKING) copy_asking_text(view.name, out, n);
	else if (view.state == COPY_COMING) copy_coming_text(view.name, view.percent, out, n);
	else copy_offer_text(view.name, out, n);
}

/* ---- this device's ROMs shared ---- */

static int turned = -1;            /* the setting, -1 not read yet */
static bool port_taken;
static uint32_t tried;
static unsigned told;              /* the last call whose copy's end was said */

bool share_here(void) {
#ifdef CW_DESKTOP
	return wanted_here();
#else
	return false;
#endif
}

static void settings_path(char *out, size_t n) { snprintf(out, n, "%s/settings.ini", g_data_dir); }

bool share_on(void) {
	if (turned < 0) {
		char path[600], v[16] = "";
		settings_path(path, sizeof path);
		turned = !settings_line_read(path, "share_roms", v, sizeof v) || strcmp(v, "off") != 0;
	}
	return turned == 1;
}

void share_turn(bool on) {
	char path[600];
	settings_path(path, sizeof path);
	turned = on;
	port_taken = false;
	tried = 0;
	settings_line_write(path, "share_roms", on ? "on" : "off", share_setting_note());
	platform_persist();
}

/* The file of `slot` as it was dumped, off the disk: the ROMs in memory
 * are laid out for the game (on the host's thread) */
static bool load(int slot, ShareFile *out) {
	const char *path = slot == SLOT_BN6 ? R.path : XR[slot - 1].path;
	out->size = (uint32_t)roms_file_size(slot);
	out->data = malloc(out->size);
	return out->data && rom_file_read(path, out->data, out->size);
}

void share_tick(void) {
	if (!share_here()) return;
	if (!share_on() || roms_missing()) {
		share_host_stop();
		return;
	}
	/* (a port another program holds: looked at again every few seconds) */
	if (port_taken && SDL_GetTicks() - tried < 5000) return;
	port_taken = !share_host_start(own_name(), roms_loaded(), the_port(), local_port() != 0, load);
	tried = SDL_GetTicks();
}

void launcher_share_end(void) { share_host_stop(); }

bool share_sending(void) { return share_host().state == HOST_SENDING; }

void share_note(char *out, size_t n) {
	ShareHost h = share_host();
	if (!share_on()) share_switch_text(NULL, out, n);
	else if (h.state == HOST_SENDING) share_sending_text(h.who.name, h.percent, out, n);
	else if (port_taken) share_port_text(the_port(), out, n);
	else share_switch_text(own_name(), out, n);
}

bool share_news(char *out, size_t n, bool *whole) {
	ShareHost h = share_host();
	if (h.last == SENT_NONE || h.call == told) return false;
	told = h.call;
	*whole = h.last == SENT_ALL;
	if (h.last == SENT_UNREAD) share_unread_text(out, n);
	else share_sent_text(h.who.name, *whole, out, n);
	return true;
}

void share_describe(FILE *f) {
	static const char *const copies[] = { [COPY_OFFERED] = "offered", [COPY_ASKING] = "asking", [COPY_COMING] = "coming" };
	static const char *const hosts[] = { [HOST_OFF] = "off", [HOST_ON] = "on", [HOST_ASKED] = "asked", [HOST_SENDING] = "sending" };
	if (!wanted_here()) return;
	if (view.state != COPY_NONE) fprintf(f, "romcopy %s\n", copies[view.state]);
	if (share_here() && !roms_missing()) fprintf(f, "romshare %s\n", hosts[share_host().state]);
}
