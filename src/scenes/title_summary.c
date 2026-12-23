/* game.h's title_summary_*. Reworked two-tab PET summary (docs/engine/summary-screens.md):
 * RESULT showcases the Cause of Defeat (or Victory) with a visual culprit slot
 * (guardian mugshot or 1:1 fatal battle snapshot), fight kind, bold culprit
 * name, area and remaining HP bar, followed by a compact 3-column telemetry
 * strip and MegaMan's reaction box with run modifiers on its tag bar; RECORDS
 * shows Library and Best cards, new unlocks (or run loadout when none) and
 * the next goal with the run's seed on its tag bar. L/R flip tabs freely and
 * A/START step RESULT -> RECORDS -> close. Drawing changes nothing. */
#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "controls_prompt.h"
#include "navi_log.h"
#include "extras.h"
#include "game.h"
#include "gfx.h"
#include "guardians.h"
#include "meta.h"
#include "pet_panel.h"
#include "platform.h"
#include "rom.h"
#include "run.h"
#include "save.h"
#include "text.h"
#include "title_lines.h"
#include "title_setup_text.h"
#include "title_summary_text.h"
#include "weekly.h"

#define SUMMARY_MIN 60   /* frames before A/START advances RESULT (a press meant for the battle) */
#define RECORDS_MIN 30   /* ... before A/START closes RECORDS: its fade, and a beat to read it */
#define TAB_MIN     12   /* frames before L/R/B switches tabs */

/* Shared layout (240x160 PET body: x 7..232, y 17..154) */
#define BOX_X 7
#define BOX_W (CORE_W - 14)   /* 226 */
#define TABS_Y 17

/* Page 0 (RESULT): Cause-of-Defeat hero showcase, 3-column tally, Navigator note */
#define HERO_Y 33
#define HERO_H 58
#define PORT_W 50             /* look_slot: 2px white edge -> 46x54 inner */
#define DOSS_X (BOX_X + PORT_W + 2)
#define DOSS_W (BOX_W - PORT_W - 2)
#define STAT_Y 93
#define STAT_H 22
#define STAT_GAP 2
#define STAT_W ((BOX_W - 2 * STAT_GAP) / 3)
#define NAV_Y 117
#define NAV_H 37

/* Page 1 (RECORDS): Library & Best cards, unlocks (or loadout), Information & seed */
#define CARD_Y 34
#define CARD_H 23
#define CARD_GAP 2
#define CARD_W ((BOX_W - CARD_GAP) / 2)
#define MID_Y 59
#define MID_H 47
#define OPENED_ROWS 4
#define NOTE_Y 108
#define NOTE_H 46
#define NOTE_LINES 3

/* Outcome badge and HP bar colours (paired with text/labels, never colour alone) */
#define COL_DEL_TAG   rgba(198, 49, 57, 255)
#define COL_WIN_TAG   rgba(16, 165, 66, 255)
#define COL_DIVE_TAG  rgba(74, 82, 189, 255)
#define COL_HP_RED    rgba(231, 74, 66, 255)
#define COL_HP_RED_HI rgba(255, 132, 115, 255)
#define COL_HP_LOW    rgba(247, 173, 33, 255)
#define COL_HP_LOW_HI rgba(255, 222, 115, 255)
#define COL_HP_GRN    rgba(49, 222, 82, 255)
#define COL_HP_GRN_HI rgba(140, 255, 156, 255)

static struct {
	bool up;
	bool records;
	bool own_run;   /* a run of the player's own waits on the title */
	EmblemNotice emblem;
	int t;
	int past;     /* layers the best has run on past what it was (title_summary_run_on) */
	SDL_Texture *snap_tex;
	bool snap_ready;
} U;

static void snap_release(void) {
	if (U.snap_tex) { SDL_DestroyTexture(U.snap_tex); U.snap_tex = NULL; }
	U.snap_ready = false;
}

void title_summary_open(bool own_run) {
	snap_release();
	memset(&U, 0, sizeof U);
	U.up = true;
	U.own_run = own_run;
}

bool title_summary_shown(void) { return U.up; }

static void switch_tab(bool to_records, int sfx) {
	if (U.records == to_records) return;
	U.records = to_records;
	U.t = 0;
	audio_sfx(sfx);
}

bool title_summary_update(void) {
	/* (a dive's end: its link kept a moment for the Board's answer, issue #769) */
	if (weekly_end_pump) weekly_end_pump();
	if (!U.records && battle_clip_update(true)) return false;
	++U.t;
	if (U.t > TAB_MIN) {
		if (U.records && !title_dive) {
			emblem_notice_tick(&U.emblem);
			if (btn_pressed(BTN_SELECT)) {
				navi_log_open_notice(FACE_MEGAMAN, &U.emblem);
				U.emblem.count = 0;
				return false;
			}
		}
		if (btn_pressed(BTN_L) || btn_pressed(BTN_LEFT)) { switch_tab(false, SFX_CURSOR); return false; }
		if (btn_pressed(BTN_R) || btn_pressed(BTN_RIGHT)) { switch_tab(true, SFX_CURSOR); return false; }
		if (U.records && btn_pressed(BTN_B)) { switch_tab(false, SFX_CANCEL); return false; }
	}
	if (U.t <= (U.records ? RECORDS_MIN : SUMMARY_MIN) || (!btn_pressed(BTN_A) && !btn_pressed(BTN_START))) return false;
	if (U.records) { battle_clip_close(); snap_release(); U.up = false; return true; }
	switch_tab(true, SFX_SELECT);
	return false;
}

/* ---- tabs ---- */

static bool records_has_news(void) {
	const char *open[1];
	return (!title_dive && (title_new_best || achievement_count(true))) || meta_unlocked(open, 1) > 0;
}

static void tabs_draw(int x0, int y0) {
	const char *names[2] = { summary_text(SM_RESULT), summary_text(SM_RECORDS) };
	look_tabs(x0 + BOX_X, y0 + TABS_Y, BOX_W, 2, U.records ? 1 : 0, names);
	if (!U.records && records_has_news()) {
		const char *mark = summary_text(SM_NEW);
		int tab_r = x0 + BOX_X + BOX_W - LOOK_TABS_IN;
		/* (perched cleanly on the RECORDS tab's upper-right lip, clear of its label) */
		look_new(tab_r - look_caps_width(mark) - 5, y0 + TABS_Y - 2, mark);
	}
}

/* ---- culprit visual slot (left of hero showcase) ---- */

/* Resolves the killer's mugshot (BN6 or Falzar portrait, or BN5's ROM), NULL if none. */
static Sprite *culprit_mugshot(int navi) {
	if (navi <= 0) return NULL;
	int face = guardian_face(navi);
	if (face >= 0) return sprite_get(SPR_MUGSHOT, face);
	int older = guardian_older_sprite(navi);
	if (older > 0) {
		const XRom *x = &XR[XROM_BN5_DS_US];
		if (x->data && x->layout && x->layout->sprite_lists)
			return sprite_get_rom(x->data, x->layout->sprite_lists, SPR_MUGSHOT, older);
	}
	return NULL;
}

/* Fallback cyber-hazard mark when a virus deletion has no battle snapshot. */
static void virus_emblem_draw(SDL_Rect f) {
	int cx = f.x + f.w / 2, cy = f.y + f.h / 2;
	for (int r = 0; r <= 12; ++r) {
		fill_rect(cx - r, cy - 12 + r, 2 * r + 1, 1, COL_DEL_TAG);
		fill_rect(cx - r, cy + 12 - r, 2 * r + 1, 1, COL_DEL_TAG);
	}
	for (int r = 0; r <= 9; ++r) {
		fill_rect(cx - r, cy - 9 + r, 2 * r + 1, 1, LOOK_NAVY_LO);
		fill_rect(cx - r, cy + 9 - r, 2 * r + 1, 1, LOOK_NAVY_LO);
	}
	fill_rect(cx - 1, cy - 6, 3, 7, LOOK_GOLD);
	fill_rect(cx - 1, cy + 3, 3, 3, LOOK_GOLD);
}

static bool snap_draw(SDL_Rect f) {
	if (!title_end.has_snap) return false;
	if (!U.snap_tex) {
		U.snap_tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, END_SNAP_W, END_SNAP_H);
		if (!U.snap_tex) return false;
		SDL_SetTextureBlendMode(U.snap_tex, SDL_BLENDMODE_NONE);
	}
	if (!U.snap_ready) {
		SDL_UpdateTexture(U.snap_tex, NULL, title_end.snap, END_SNAP_W * 4);
		U.snap_ready = true;
	}
	/* (1:1 crisp pixels centred inside the slot, no fractional downscale) */
	int cw = f.w < END_SNAP_W ? f.w : END_SNAP_W, ch = f.h < END_SNAP_H ? f.h : END_SNAP_H;
	SDL_Rect src = { (END_SNAP_W - cw) / 2, (END_SNAP_H - ch) / 2, cw, ch };
	SDL_Rect dst = { f.x + (f.w - cw) / 2, f.y + (f.h - ch) / 2, cw, ch };
	SDL_RenderCopy(P.renderer, U.snap_tex, &src, &dst);
	return true;
}

static void portrait_draw(int x0, int y0) {
	int sx = x0 + BOX_X, sy = y0 + HERO_Y;
	SDL_Rect f = look_slot(sx, sy, PORT_W, HERO_H);
	if (title_won) {
		Sprite *mm = sprite_get(SPR_MUGSHOT, FACE_MEGAMAN);
		if (mm) sprite_draw_frame(mm, 0, 0, f.x + f.w / 2, f.y + f.h / 2, false, 0, 0);
		look_corners(sx - 1, sy - 1, PORT_W + 2, HERO_H + 2);
		return;
	}
	Sprite *mug = culprit_mugshot(title_end.navi);
	if (mug) {
		sprite_draw_frame(mug, 0, 0, f.x + f.w / 2, f.y + f.h / 2 - 1, false, 0, 0);
		const Guardian *g = guardian(title_end.navi);
		fill_rect(f.x, f.y + f.h - 2, f.w, 2, rgba(g->r, g->g, g->b, 255));
		return;
	}
	if (snap_draw(f)) return;
	virus_emblem_draw(f);
}

/* ---- cause-of-defeat dossier (right of hero showcase) ---- */

static void hp_bar_draw(int x, int y, int w, int hp, int max_hp, bool friendly) {
	fill_rect(x, y, w, 7, LOOK_PAGE);
	fill_rect(x + 1, y + 1, w - 2, 5, LOOK_NAVY_LO);
	int inner = w - 2;
	int fill = max_hp > 0 && hp > 0 ? (hp * inner + max_hp - 1) / max_hp : 0;
	if (fill > inner) fill = inner;
	if (fill <= 0) return;
	bool low = !friendly && max_hp > 0 && hp * 4 <= max_hp;
	SDL_Color body = friendly ? COL_HP_GRN : low ? COL_HP_LOW : COL_HP_RED;
	SDL_Color hi = friendly ? COL_HP_GRN_HI : low ? COL_HP_LOW_HI : COL_HP_RED_HI;
	fill_rect(x + 1, y + 1, fill, 2, hi);
	fill_rect(x + 1, y + 3, fill, 3, body);
}

static void dossier_headline(SDL_Rect f, int y) {
	const char *name = title_won ? summary_text(SM_FALLEN)
		: title_end.foe_name[0] ? title_end.foe_name
		: title_end.navi ? guardian(title_end.navi)->name
		: summary_text(SM_UNKNOWN_FOE);
	char extra[8] = "";
	if (!title_won && title_end.foes_alive > 1) summary_extra_foes(extra, sizeof extra, title_end.foes_alive - 1);
	int ew = extra[0] ? look_text_width(extra) + 4 : 0;
	int avail = f.w - 8 - ew;
	int nw = text_width(name);
	if (nw <= avail) {
		text_draw(f.x + 5, y + 1, name, LOOK_NAVY_LO, TEXT_LEFT);
		text_draw(f.x + 4, y, name, LOOK_TEXT, TEXT_LEFT);
		if (extra[0]) look_text(f.x + 4 + nw + 4, y, extra, LOOK_EDGE_HI, LOOK_SHADE, TEXT_LEFT);
	} else {
		look_text(f.x + 4, y, name, LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
		if (extra[0]) look_text(f.x + f.w - 4, y, extra, LOOK_EDGE_HI, LOOK_SHADE, TEXT_RIGHT);
	}
}

static void dossier_footer(SDL_Rect f, int y) {
	char buf[24];
	if (title_won && title_end.mm_max_hp > 0) {
		hp_bar_draw(f.x + 4, y + 2, 64, title_end.mm_hp, title_end.mm_max_hp, true);
		summary_hp(buf, sizeof buf, title_end.mm_hp, title_end.mm_max_hp);
		look_caps(f.x + 73, y + 3, buf, LOOK_TEXT, LOOK_NAVY_LO);
		return;
	}
	if (!title_won && title_end.foe_max_hp > 0) {
		hp_bar_draw(f.x + 4, y + 2, 64, title_end.foe_hp, title_end.foe_max_hp, false);
		summary_hp(buf, sizeof buf, title_end.foe_hp, title_end.foe_max_hp);
		bool low = title_end.foe_hp * 4 <= title_end.foe_max_hp;
		look_caps(f.x + 73, y + 3, buf, low ? LOOK_GOLD : LOOK_TEXT, LOOK_NAVY_LO);
		return;
	}
	const char *sub = !title_won && title_end.navi ? guardian(title_end.navi)->epithet : summary_layer(buf, sizeof buf, run_reached());
	look_text(f.x + 4, y, sub, LOOK_DIM, LOOK_NAVY_LO, TEXT_LEFT);
}

static void dossier_draw(int x0, int y0) {
	SDL_Rect f = look_box(x0 + DOSS_X, y0 + HERO_Y, DOSS_W, HERO_H, LOOK_NAVY);
	/* Row 1: outcome pill tag + fight kind */
	const char *badge = summary_text(title_won ? SM_CLEARED : title_dive ? SM_DIVE_OVER : SM_DELETED);
	SDL_Color badge_col = title_won ? COL_WIN_TAG : title_dive ? COL_DIVE_TAG : COL_DEL_TAG;
	int bw = look_caps_width(badge) + 8;
	look_tag(f.x + 4, f.y + 1, bw, 7, badge, badge_col);
	const char *kind = summary_fight_kind(title_end.kind);
	if (*kind) look_caps(f.x + 4 + bw + 5, f.y + 2, kind, LOOK_GOLD, LOOK_NAVY_LO);
	/* Row 2: bold culprit headline */
	dossier_headline(f, f.y + 11);
	/* Row 3: location */
	const char *where = title_end.area[0] ? title_end.area : title_cause;
	look_text(f.x + 4, f.y + 26, where, LOOK_EDGE_HI, LOOK_SHADE, TEXT_LEFT);
	/* Row 4: forensic HP bar or epithet */
	dossier_footer(f, f.y + 40);
}

/* ---- 3-column run telemetry strip & MegaMan's reaction ---- */

static void stat_cell_draw(int x, int y, int w, int h, const char *label, const char *value, bool mark_new) {
	SDL_Rect r = look_panel(x, y, w, h);
	look_caps(r.x + 2, r.y, label, LOOK_EDGE_HI, LOOK_PANEL_SHADE);
	if (mark_new) look_new(r.x + r.w - look_caps_width(summary_text(SM_NEW)) - 1, r.y, summary_text(SM_NEW));
	look_text(r.x + 2, r.y + 6, value, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_LEFT);
}

static void stats_strip_draw(int x0, int y0) {
	char v0[24], v1[24], v2[24];
	summary_layer(v0, sizeof v0, run_reached());
	int x = x0 + BOX_X, y = y0 + STAT_Y;
	stat_cell_draw(x, y, STAT_W, STAT_H, summary_text(SM_REACHED), v0, title_new_best && !title_dive);
	if (title_dive) {
		const WeeklyEnd *e = weekly_last_end();
		summary_crew(v1, sizeof v1, e->crew_fought, e->crew_won);
		summary_place(v2, sizeof v2, e->place);
		stat_cell_draw(x + STAT_W + STAT_GAP, y, STAT_W, STAT_H, summary_text(SM_CREW), v1, false);
		stat_cell_draw(x + 2 * (STAT_W + STAT_GAP), y, BOX_W - 2 * (STAT_W + STAT_GAP), STAT_H, summary_text(SM_PLACE), v2, false);
		return;
	}
	snprintf(v1, sizeof v1, "%d", run.viruses_deleted);
	snprintf(v2, sizeof v2, "%d", run.bosses_beaten);
	stat_cell_draw(x + STAT_W + STAT_GAP, y, STAT_W, STAT_H, summary_text(SM_VIRUSES), v1, false);
	stat_cell_draw(x + 2 * (STAT_W + STAT_GAP), y, BOX_W - 2 * (STAT_W + STAT_GAP), STAT_H, summary_text(SM_NAVIS), v2, false);
}

/* Modifiers pill (helpers / extras off / threat) on the NAVIGATOR bar's right,
 * keeping the top band's diagonal stripes completely unobstructed. */
static void modifiers_tag_draw(int bx, int by, int bw, int used) {
	char names[64] = "", off[96], s[160] = "";
	int on = 0, out = extras_off_names(off, sizeof off, run.extras_off, " ");
	for (int h = 0; h < HELPERS; ++h)
		if (run.helpers >> h & 1) {
			size_t m = strlen(names);
			snprintf(names + m, sizeof names - m, "%s%s", m ? " " : "", meta_helper(h)->name);
			++on;
		}
	int max_w = bw - used - 22;
	if (on || out) {
		summary_band(s, sizeof s, on ? names : NULL, out ? off : NULL);
		if (look_caps_width(s) > max_w) summary_band_count(s, sizeof s, on, out);
	} else if (run.threat > 0 && !title_dive) {
		summary_threat(s, sizeof s, run.threat);
	} else {
		return;
	}
	if (look_caps_width(s) > max_w) return;
	int tw = look_caps_width(s) + 8;
	look_tag(bx + bw - tw - 3, by + 1, tw, 7, s, LOOK_BAND);
}

static void navigator_note_draw(int x0, int y0) {
	int bx = x0 + BOX_X, by = y0 + NAV_Y;
	SDL_Rect r = look_info(bx, by, BOX_W, NAV_H, " ");
	int used = battle_clip_draw(bx + 3, by + 1, true);
	if (!used) {
		const char *label = summary_text(SM_NAVIGATOR);
		look_caps(bx + 4, by + 2, label, LOOK_PAGE, rgba(0, 0, 0, 0));
		used = look_caps_width(label);
	}
	modifiers_tag_draw(bx, by, BOX_W, used);
	fill_rect(r.x, r.y, r.w, r.h, LOOK_PAGE);
	int first = title_won ? SUMMARY_WON : SUMMARY_LOST_HOW;
	int then = title_won ? SUMMARY_WON_HOW
		: title_learned[0] ? SUMMARY_LEARNED : title_new_best ? SUMMARY_BEST : run_reached() <= 2 ? SUMMARY_ROUGH : SUMMARY_FURTHER;
	char say[96];
	const char *a = title_dive && !title_won ? summary_dive_words(false) : summary_words(first);
	const char *b = title_dive && !title_won ? summary_dive_words(true) : summary_words(then);
	int tw = r.w - 8;
	snprintf(say, sizeof say, "%s|%s", a, b);
	if (look_wrapped_lines(say, tw) > 2) snprintf(say, sizeof say, "%s %s", a, b);
	look_wrapped(say, r.x + 4, r.y + 1, tw, 2, LOOK_INK, LOOK_INK_SHADE);
}

/* ---- Page 1: RECORDS ---- */

static void best_words(char *out, size_t n) {
	int layer = title_dive ? title_dive
		: run_reached() > profile.best_depth && !profile_run_seeded() ? run_reached() : profile.best_depth;
	summary_layer(out, n, layer + U.past);
}

static void records_cards_draw(int x0, int y0) {
	char lv[24], bv[24];
	int added = title_dive ? 0 : meta_library_new();
	summary_library(lv, sizeof lv, meta_library_count(-1), added);
	best_words(bv, sizeof bv);
	int x = x0 + BOX_X, y = y0 + CARD_Y;
	stat_cell_draw(x, y, CARD_W, CARD_H, summary_text(SM_LIBRARY), lv, added > 0);
	stat_cell_draw(x + CARD_W + CARD_GAP, y, BOX_W - CARD_W - CARD_GAP, CARD_H, summary_text(title_dive ? SM_WEEK : SM_BEST), bv,
		title_new_best && !title_dive);
}

static void loadout_row(SDL_Rect f, int i, const char *label, const char *value) {
	int y = f.y + 2 + i * 13;
	look_text(f.x + 8, y, label, LOOK_EDGE_HI, LOOK_SHADE, TEXT_LEFT);
	look_text(f.x + f.w - 8, y, value, LOOK_TEXT, LOOK_SHADE, TEXT_RIGHT);
}

static void records_middle_draw(int x0, int y0) {
	SDL_Rect f = look_box(x0 + BOX_X, y0 + MID_Y, BOX_W, MID_H, LOOK_NAVY);
	const char *open[OPENED_ROWS];
	int n = meta_unlocked(open, OPENED_ROWS);
	if (n > 0) {
		int step = n >= 4 ? 10 : 12;
		int top = f.y + (f.h - n * step) / 2;
		const char *mark = summary_text(SM_NEW);
		int mw = look_caps_width(mark) + 6;
		for (int i = 0; i < n; ++i) {
			int y = top + i * step;
			look_new(f.x + 8, y + 3, mark);
			look_text(f.x + 8 + mw, y, open[i], LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
		}
		return;
	}
	/* (nothing unlocked: show what the player brought so RECORDS never opens on an empty void) */
	char net[32], form[32];
	summary_form(form, sizeof form, meta_form_name(run.form), run.cross ? guardian(run.cross)->name : NULL);
	loadout_row(f, 0, summary_text(SM_FOLDER), meta_folder(run.folder)->name);
	loadout_row(f, 1, summary_text(SM_FORM), form);
	loadout_row(f, 2, summary_text(SM_NET), title_dive ? summary_text(SM_NET_DEEP) : summary_net_mode(net, sizeof net, run.mode, run.threat));
}

static void records_note_draw(int x0, int y0) {
	int bx = x0 + BOX_X, by = y0 + NOTE_Y;
	SDL_Rect r = look_info(bx, by, BOX_W, NOTE_H, title_dive ? summary_text(SM_INFORMATION) : " ");
	if (!title_dive) {
		char code[12], s[32];
		summary_seed(s, sizeof s, setup_seed_code(code, sizeof code, run.seed));
		int tw = look_caps_width(s) + 8;
		look_tag(bx + BOX_W - tw - 3, by + 1, tw, 7, s, LOOK_BAND);
		const char *label = achievement_count(true) ? "NEW EMBLEMS" : "NAVI LOG";
		if (control_tag_width(BTN_SELECT, label) + tw + 10 > BOX_W) label = "NAVI LOG";
		control_tag(bx + 3 + control_tag_width(BTN_SELECT, label), by + 1, BTN_SELECT, label);
	}
	fill_rect(r.x, r.y, r.w, r.h, LOOK_PAGE);
	if (U.emblem.count) {
		emblem_notice_draw(&U.emblem, r);
		return;
	}
	/* (a dive's: what becomes of what was found there, and where the player's own run is) */
	const char *next = title_dive ? summary_text(U.own_run ? SM_DIVE_BACK : SM_DIVE_NEW) : profile_run_seeded() ? summary_text(SM_SEEDED) : meta_next_goal();
	if (next) look_wrapped(next, r.x + 5, r.y + 1, r.w - 10, NOTE_LINES, LOOK_INK, LOOK_INK_SHADE);
}

void title_summary_draw(int x0, int y0) {
	pet_panel_draw(x0, y0, summary_text(title_dive ? SM_DIVE : SM_RESULT));
	tabs_draw(x0, y0);
	if (!U.records) {
		portrait_draw(x0, y0);
		dossier_draw(x0, y0);
		stats_strip_draw(x0, y0);
		navigator_note_draw(x0, y0);
	} else {
		records_cards_draw(x0, y0);
		records_middle_draw(x0, y0);
		records_note_draw(x0, y0);
	}
	look_fade_in(x0, y0, CORE_W, CORE_H, U.t);
}

void title_summary_run_on(int past) { U.past = past; }

/* (where stat_cell_draw has it, over whatever has gone dark: redder the
 * farther it has run, its shade gone with the panel) */
void title_summary_best_draw(int x0, int y0) {
	enum { INSET_X = 5, INSET_Y = 8, REDDEST = 40, DARK = 10 };
	char bv[24];
	int red = U.past < REDDEST ? U.past : REDDEST, left = U.past < DARK ? DARK - U.past : 0;
	best_words(bv, sizeof bv);
	look_text(x0 + BOX_X + CARD_W + CARD_GAP + INSET_X, y0 + CARD_Y + INSET_Y, bv,
		rgba(247 + 8 * red / REDDEST, 255 - 119 * red / REDDEST, 247 - 127 * red / REDDEST, 255), rgba(0, 74 * left / DARK, 41 * left / DARK, 255), TEXT_LEFT);
}

/* The summary in the state's words (capture.c's state; tests/scenarios
 * reads them). Preserves every existing field and adds the closing fight's
 * culprit, kind, remaining HP and snapshot flag. Reads alone. */
void title_summary_describe(FILE *f) {
	if (!U.up) return;
	if (U.records) fprintf(f, "emblemnotice %s\n", U.emblem.count ? achievement_row(U.emblem.page, U.emblem.row).name : "off");
	const char *open[OPENED_ROWS];
	int n = meta_unlocked(open, OPENED_ROWS);
	fprintf(f, "page %s\nended %s\ncause %s\nreached %d\nviruses %d\nnavis %d\nlearned %s\nnewbest %s\nopened", U.records ? "records" : "result",
		title_won ? "won" : "deleted", title_cause, run_reached(), run.viruses_deleted, run.bosses_beaten, title_learned[0] ? title_learned : "none",
		title_new_best ? "yes" : "no");
	for (int i = 0; i < n; ++i) fprintf(f, "%s %s", i ? "," : "", open[i]);
	fprintf(f, "%s\n", n ? "" : " nothing");
	fprintf(f, "culprit %s\nfightkind %s\nculprithp %d/%d\nsnapshot %s\n",
		title_end.foe_name[0] ? title_end.foe_name : "none", summary_fight_key(title_end.kind),
		title_end.foe_hp, title_end.foe_max_hp, title_end.has_snap ? "yes" : "no");
	/* (the closest unlock, the shelf's hint or its plain sentence: issue #864) */
	const char *next = title_dive ? NULL : profile_run_seeded() ? summary_text(SM_SEEDED) : meta_next_goal();
	fprintf(f, "nextgoal %s\n", next ? next : "none");
	/* (the run's seed, as the band shows it, and whether it was typed: issue #915) */
	char code[12];
	fprintf(f, "seed %s\nseeded %s\n", setup_seed_code(code, sizeof code, run.seed), profile_run_seeded() ? "yes" : "no");
	/* (a dive's end: its crew's battles and its place, 0 still asked, -1 no answer) */
	const WeeklyEnd *e = weekly_last_end();
	if (title_dive) fprintf(f, "diveend crew %d/%d place %d\n", e->crew_won, e->crew_fought, e->place);
}
