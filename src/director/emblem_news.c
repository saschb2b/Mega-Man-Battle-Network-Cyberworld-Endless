/* emblem_news.h. */
#include "emblem_news.h"

#include <stdio.h>

#include "achievements.h"
#include "audio.h"
#include "capsule.h"
#include "capsule_text.h"
#include "emblem_art.h"
#include "pet_look.h"
#include "pet_options.h"
#include "platform.h"

#define FRAMES 210
#define READ 60

static EmblemNotice got;
static char heading[16];

static AchievementRow row(void) { return achievement_row(got.page, got.row); }

static void draw(int x, int y, int t) {
	AchievementRow r = row();
	emblem_slot(x + CAPSULE_ICON_X, y + CAPSULE_ICON_Y, r, false, t);
	capsule_alert_draw(x, y, heading, r.name, capsule_emblem_does);
	/* (a glint on its gold as it comes up) */
	if (t < 12 || t >= 30) return;
	int k = 4 - (t - 12) / 5, cx = x + CAPSULE_ICON_X + 20, cy = y + CAPSULE_ICON_Y + 1;
	fill_rect(cx - k, cy, 2 * k + 1, 1, LOOK_TEXT);
	fill_rect(cx, cy - k, 1, 2 * k + 1, LOOK_TEXT);
}

static void tick(int t) {
	if (t == 1) audio_sfx(SFX_GOT);
}

static bool act(void) {
	pet_navi_log_open(&got);
	return true;
}

/* The pinned goal's count, told as a request's is when it goes up. One just
 * pinned, or another profile's, is only noted. */
static void pinned_count(void) {
	static int id = -1, had;
	AchievementRow r;
	if (!achievement_pinned(&r)) { id = -1; return; }
	bool more = r.id == id && r.value > had && r.target > 1;
	id = r.id;
	had = r.value;
	if (!more) return;
	CapsuleLine line = { .mark = CAPSULE_PLAIN };
	SDL_strlcpy(line.text, r.name, sizeof line.text);
	snprintf(line.value, sizeof line.value, "%d/%d", r.value, r.target);
	capsule_say("goal", &line, 150);
}

void emblem_news_frame(bool field) {
	if (!field) return;
	if (P.frame % 30 == 0) {
		achievement_dive();
		pinned_count();
	}
	/* (left for Records to tell where none was told: taken only as it can show) */
	if (capsule_has("emblem")) return;
	got.count = achievement_notice(&got.page, &got.row);
	if (!got.count) return;
	if (got.count > 1) snprintf(heading, sizeof heading, "%d %s", got.count, capsule_emblems);
	else snprintf(heading, sizeof heading, "%s", capsule_emblem);
	capsule_post(&(CapsuleNews){ .name = "emblem", .w = capsule_alert_width(heading, row().name, capsule_emblem_does), .h = CAPSULE_ALERT_H,
		.frames = FRAMES, .read = READ, .rim = LOOK_PANEL_GOLD, .draw = draw, .tick = tick, .act = act });
}

void emblem_news_describe(FILE *f) {
	fprintf(f, "emblemnotice %s\nemblems", capsule_has("emblem") ? row().name : "off");
	for (int p = 0; p < achievement_pages(); ++p)
		for (int i = 0; i < achievement_rows(p); ++i) {
			AchievementRow r = achievement_row(p, i);
			if (r.fresh) fprintf(f, " [%s]", r.name);
		}
	fprintf(f, "\n");
}
