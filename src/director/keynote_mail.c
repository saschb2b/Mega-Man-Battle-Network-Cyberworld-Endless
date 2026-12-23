/* keynote_mail.h. */
#include "keynote_mail.h"

#include <stdint.h>
#include <stdio.h>

#include "bn6.h"
#include "bn6_expression.h"
#include "capsule.h"
#include "emu.h"
#include "gamecall.h"
#include "gfx.h"
#include "keynote_show.h"
#include "keynote_slides.h"
#include "keynote_words.h"
#include "pet_look.h"
#include "pet_text.h"
#include "save.h"

#define FRAMES 600   /* the capsule offers it for, */
#define READ 90      /* ... and enough of them */
#define SAID 180     /* ... it says why there is no show for */

/* Profile.keynote: once seen, and how often MegaMan told of the mail */
enum { KEYNOTE_SEEN = 0x80, KEYNOTE_TOLD = 0x7F /* the count's bits */ };

/* E-Mail's step while its list takes input, and while a letter is open (bn6f off_8127AF8) */
enum { AT_LIST = 4, AT_LETTER = 8 };

static bool rings, counted;

bool keynote_seen(void) { return (profile.keynote & KEYNOTE_SEEN) != 0; }
int keynote_offered(void) { return profile.keynote & KEYNOTE_TOLD; }

/* It counts as seen as it begins, and not where the game could not be kept or its hall made */
static void told(bool stands) {
	if (!stands) {
		CapsuleLine line = { .mark = CAPSULE_WARN };
		snprintf(line.text, sizeof line.text, "%s", keynote_no_room);
		capsule_say("video", &line, SAID);
	} else if (!keynote_seen()) {
		profile.keynote |= KEYNOTE_SEEN;
		profile_save();
	}
}

static bool watch(void) {
	/* (the week's dive runs against the others' clocks) */
	if (save_slot_weekly()) return false;
	bool opens = keynote_open(told);
	if (!opens) told(false);
	return opens;
}

/* ---- on the Data Capsule ---- */

/* The PET as BN6's picture has it in its corner, ringing */
static void draw(int x, int y, int t) {
	int cx = x + CAPSULE_ICON_X + 11, cy = y + CAPSULE_ICON_Y + 11, ring = t / 8 % 4;
	keynote_pet(cx - 8, cy - 10);
	for (int r = 0; r < 2 && r < ring; ++r)
		for (int side = -1; side <= 1; side += 2) fill_rect(cx + side * (9 + 2 * r) - (side < 0), cy - 5 - r, 1, 5 + 2 * r, LOOK_GOLD);
	capsule_alert_draw(x, y, keynote_new_mail, keynote_subject, keynote_does);
}

static void tick(int t) {
	if (t != 1 || counted) return;
	counted = true;
	if (rings) game_call_queue(BN6_PLAY_SOUND, BN6_SOUND_MAIL, 0);
	++profile.keynote;
	profile_save();
}

void keynote_offer(bool ring) {
	rings = ring;
	counted = false;
	capsule_post(&(CapsuleNews){ .name = "mail", .w = capsule_alert_width(keynote_new_mail, keynote_subject, keynote_does), .h = CAPSULE_ALERT_H,
		.frames = FRAMES, .read = READ, .rim = LOOK_PANEL_GOLD, .draw = draw, .tick = tick, .act = watch });
}

bool keynote_offers(void) { return capsule_has("mail"); }

/* ---- in E-Mail ---- */

/* E-Mail's step where it is open, and the mail under its cursor; -1 elsewhere */
static int mail_step(int *mail) {
	if (emu_read8(emu_read32(BN6_TOOLKIT)) != BN6_MODE_SUBMENU) return -1;
	uint32_t m = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_SUBMENU);
	if (m < BN6_EWRAM || m >= BN6_EWRAM_END || emu_read8(m) != BN6_SUBMENU_MAIL || emu_read8(m + BN6_SUBMENU_STATE) != 4) return -1;
	unsigned at = emu_read16(m + BN6_MAIL_ROW) + emu_read16(m + BN6_MAIL_SCROLL);
	if (at >= emu_read16(m + BN6_MAIL_SHOWN) || at >= BN6_MAIL_MAX) return -1;
	*mail = emu_read16(BN6_MAIL_ENTRIES + BN6_MAIL_ENTRY * at + BN6_MAIL_ID);
	return emu_read8(m + BN6_SUBMENU_STEP);
}

const char *keynote_mail_frame(bool visiting) {
	static bool open;
	int mail = 0, step = mail_step(&mail);
	bool closed = open && step == AT_LIST;
	open = step == AT_LETTER && mail == PET_MAIL_FILM;
	if (!closed) return NULL;
	/* (the Square's people go on while a show would play) */
	if (visiting) return keynote_at_home;
	if (watch()) capsule_drop("mail");
	return NULL;
}
