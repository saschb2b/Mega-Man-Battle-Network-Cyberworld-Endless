/* analytics_online.h. Online play's events, written as analytics.c writes
 * its own (analytics_payload.h) and sent the same way: only where the
 * session sends, nothing but numbers and the words below. */
#include "analytics_online.h"

#include <stddef.h>
#include <stdio.h>

#include "analytics.h"
#include "analytics_payload.h"
#include "meta.h"
#include "online_visit.h"
#include "weekly.h"

/* The visit's end as the statistics name it */
static const char *visit_end(int ended) {
	static const char *const words[] = {
		[VISIT_END_NONE] = "closed",             [VISIT_END_LEFT] = "left",
		[VISIT_END_CANCELLED] = "called off",    [VISIT_END_UNREACHABLE] = "no answer",
		[VISIT_END_VERSION] = "another version", [VISIT_END_ROM] = "another ROM",
		[VISIT_END_NAME] = "name refused",       [VISIT_END_FULL] = "full",
		[VISIT_END_BARRED] = "barred",           [VISIT_END_REMOVED] = "removed",
		[VISIT_END_LOST] = "lost",               [VISIT_END_BROKEN] = "not built",
		[VISIT_END_DIVE] = "dive",               [VISIT_END_MAINTENANCE] = "maintenance",
		[VISIT_END_OLD_SERVER] = "older server", [VISIT_END_MOVED] = "another Square",
	};
	return ended >= 0 && ended < (int)(sizeof words / sizeof *words) && words[ended] ? words[ended] : "closed";
}

/* (seconds as whole minutes, rounded) */
static int minutes(int seconds) { return (seconds + 30) / 60; }

void analytics_visit(int ended, int seconds, bool official) {
	if (!analytics_sends()) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	analytics_event_begin(&j, out, sizeof out, "online-visit");
	json_member(&j, "system", analytics_system());
	json_member(&j, "ended", visit_end(ended));
	if (seconds >= 0) json_int(&j, "minutes", minutes(seconds));
	json_bool(&j, "official", official);
	analytics_event_send(&j);
}

static const char *battle_end(int how) {
	static const char *const words[] = { "won", "lost", "over", "disconnected", "apart", "stopped", "left" };
	return how >= 0 && how < (int)(sizeof words / sizeof *words) ? words[how] : "stopped";
}

void analytics_netbattle(const AnalyticsBattle *b) {
	if (!analytics_sends() || !b) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	analytics_event_begin(&j, out, sizeof out, "netbattle");
	json_member(&j, "system", analytics_system());
	json_member(&j, "result", battle_end(b->how));
	json_int(&j, "side", b->side);
	json_int(&j, "delay", b->delay);
	json_int(&j, "window", b->window);
	json_int(&j, "rollbacks", b->rollbacks);
	json_int(&j, "deepest", b->deepest);
	json_int(&j, "stalls", b->stalls);
	json_int(&j, "worst_tick_ms", b->worst_tick_ms > 0 ? (int)(b->worst_tick_ms + 0.5) : 0);
	json_int(&j, "lent", b->lent);
	json_int(&j, "udp", b->udp);
	if (b->frames > 0) json_int(&j, "seconds", (b->frames + 30) / 60);
	analytics_event_send(&j);
}

void analytics_trade(bool board) {
	if (!analytics_sends()) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	analytics_event_begin(&j, out, sizeof out, "online-trade");
	json_bool(&j, "board", board);
	analytics_event_send(&j);
}

void analytics_watch(int how, int seconds) {
	static const char *const words[] = { "end", "left", "too slow", "stopped", "lost" };
	if (!analytics_sends()) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	analytics_event_begin(&j, out, sizeof out, "online-watch");
	json_member(&j, "ended", how >= 0 && how < (int)(sizeof words / sizeof *words) ? words[how] : "stopped");
	if (seconds >= 0) json_int(&j, "seconds", seconds);
	analytics_event_send(&j);
}

void analytics_dive_start(int form, unsigned off, uint32_t folder_hash) {
	if (!analytics_sends()) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	char hash[12];
	snprintf(hash, sizeof hash, "%08x", (unsigned)folder_hash);
	analytics_event_begin(&j, out, sizeof out, "deepnet-start");
	json_member(&j, "form", meta_form_name(form));
	json_bool(&j, "standard", !(off & WEEKLY_START_SETUP));
	json_bool(&j, "fresh", !(off & WEEKLY_START_MEGAMAN));
	json_member(&j, "folder", hash);
	analytics_event_send(&j);
}

void analytics_dive_post(int layer, int act, bool won) {
	if (!analytics_sends()) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	analytics_event_begin(&j, out, sizeof out, "deepnet-post");
	json_int(&j, "layer", layer);
	json_int(&j, "act", act);
	json_bool(&j, "won", won);
	analytics_event_send(&j);
}

void analytics_dive_together(int layers, int shared, int most, int crew, int parties, int party) {
	if (!analytics_sends()) return;
	char out[ANALYTICS_PAYLOAD];
	Json j;
	analytics_event_begin(&j, out, sizeof out, "deepnet-together");
	json_int(&j, "layers", layers);
	json_int(&j, "shared", shared);
	json_int(&j, "most", most);
	json_int(&j, "crew", crew);
	json_int(&j, "parties", parties);
	json_int(&j, "party", party);
	analytics_event_send(&j);
}
