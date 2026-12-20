/* options_news.h. The release's notes as GitHub's page has them, a page at
 * a time: first its cover (the tagline in the bold letters, the summary
 * under it), then an entry a page, its section's name in small capitals
 * and the page's number over BN6's list window, the entry's heading in the
 * bold letters, its paragraphs and points (the PET's gold arrow before
 * each) in the list's thin ones, space between them; Left and Right turn
 * the pages, Up and Down scroll a long one. Under the window the buttons
 * as SAVES has them, STATUS's pills, the action NaviCust's green RUN!,
 * each with its key. An entry's picture stands under its heading at half
 * the game's scale (each pixel of it four of the capture's, mixed), SELECT
 * shows it whole over the box. Where the update is on the releases page
 * (a handheld with no browser), A shows that page's QR code for a phone,
 * whole as a picture is. The notes are laid out once, as the box opens, a
 * page's picture unpacked as the page shows: drawing changes nothing. */
#include "options_news.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "controls.h"
#include "controls_prompt.h"
#include "gfx.h"
#include "options.h"
#include "pet_panel.h"
#include "platform.h"
#include "qr.h"
#include "touch.h"
#include "update.h"
#include "update_pictures.h"
#include "update_text.h"

#define BOX_WAIT 30          /* frames before it takes a press: a menu's A mashed is no Update */
#define HEAD_Y 20            /* the section's name and the page's number */
#define WIN_X 7
#define WIN_Y 30
#define WIN_W (CORE_W - 2 * WIN_X)
#define WIN_H 102
#define VIEW_H (WIN_H - 2 * LOOK_FRAME)
#define TEXT_IN 5            /* the letters in from the field's left */
#define TEXT_W (WIN_W - LOOK_FRAME - LOOK_FRAME_BAR - 2 * TEXT_IN)
#define POINT_IN 9           /* a point's letters after its arrow */
#define GAP 5                /* between paragraphs, under a heading */
#define BUTTON_Y (WIN_Y + WIN_H + 4)
#define BUTTON_W 108
#define BUTTON_GAP 6
#define PARS_MAX 700
#define PAGES_MAX 120
#define TEXT_MAX (48 * 1024)
#define BOLD_LINES 4         /* a heading's or the tagline's, at most */
#define BOLD_LEN 96
#define CODE_K 3             /* the QR code's module, in pixels */
#define CODE_QUIET 2         /* ... its white edge, in modules */
#define CODE_UNDER 14        /* ... the words under it */

/* A paragraph's kind, by its mark in update.json's changes */
enum { P_TAGLINE, P_SUMMARY, P_SECTION, P_HEADING, P_POINT, P_PARA, P_PICTURE };

typedef struct {
	int at, skip;     /* its letters' start, and its mark's to leave off */
	int kind, lines;  /* (P_*), its lines */
	int y, page;      /* its top within its page, and the page (-1: a section's name, over its pages) */
	int h;            /* its height: its lines', or its picture's at half scale */
	int pic, w;       /* a picture's place in the file, and its width at half scale */
} Par;

typedef struct {
	int section;      /* the section it stands in (a paragraph), -1 none */
	int h;            /* its height, the scroll's reach */
} Page;

/* The box stays up through a download or a handoff. A desktop may take
 * the request but never open a window, so keep the alternatives in view. */
typedef enum {
	N_NEWS, N_SITE, N_NO_SITE, N_COPIED, N_NO_COPY, N_PROGRESS, N_FAILED, N_READY, N_SAVED, N_NO_INSTALLER
} NewsView;

static struct {
	bool open, first, zoom, coding;
	NewsView view;
	int t, page, scroll, pars, pages;
	char text[TEXT_MAX];
	Par par[PARS_MAX];
	Page pg[PAGES_MAX];
	/* the shown page's picture, unpacked: whole and at half scale */
	SDL_Texture *full, *half;
	int shown, full_w, full_h;   /* (its place in the file, -1 none) */
	/* the release page's QR code, made as A first shows it */
	SDL_Texture *code;
	int code_side;
} K;

static bool browser(void) { return K.view == N_SITE || K.view == N_NO_SITE || K.view == N_COPIED || K.view == N_NO_COPY; }
static bool busy(void) { return K.view == N_PROGRESS || K.view == N_READY; }

/* ---- the notes laid out ---- */

static const char *par_text(const Par *p) { return K.text + p->at + p->skip; }

/* a line's kind by its mark, and the mark's length */
static int kind_of(const char *s, int *skip) {
	static const struct { const char *mark; int kind; } marks[] = {
		{ "= ", P_TAGLINE }, { "> ", P_SUMMARY }, { "## ", P_SECTION }, { "# ", P_HEADING }, { "- ", P_POINT }, { "@", P_PICTURE } };
	for (size_t i = 0; i < sizeof marks / sizeof *marks; ++i)
		if (!strncmp(s, marks[i].mark, strlen(marks[i].mark))) {
			*skip = (int)strlen(marks[i].mark);
			return marks[i].kind;
		}
	*skip = 0;
	return P_PARA;
}

/* `s` in the bold letters, in lines no wider than `w`, broken at spaces:
 * how many (each into `out` where it is given) */
static int bold_wrap(const char *s, int w, char out[][BOLD_LEN]) {
	int n = 0;
	while (*s && n < BOLD_LINES) {
		while (*s == ' ') ++s;
		size_t len = strlen(s), cut = 0;
		for (size_t k = 1; k <= len && k < BOLD_LEN; ++k) {
			if (s[k] != ' ' && s[k]) continue;
			char t[BOLD_LEN];
			snprintf(t, sizeof t, "%.*s", (int)k, s);
			if (text_width(t) > w) break;
			cut = k;
		}
		if (!cut) cut = len < BOLD_LEN - 1 ? len : BOLD_LEN - 1;
		if (out) snprintf(out[n], BOLD_LEN, "%.*s", (int)cut, s);
		++n;
		s += cut;
	}
	return n;
}

static bool bold(int kind) { return kind == P_TAGLINE || kind == P_HEADING || kind == P_SECTION; }

/* a paragraph onto page `page`, wrapped as its kind sets it; a picture
 * ("@N WxH") its room at half scale, where pictures can come */
static void add(int at, int skip, int kind, int page) {
	Par *p = &K.par[K.pars];
	*p = (Par){ at, skip, kind, 0, 0, page, 0, -1, 0 };
	if (kind == P_PICTURE) {
		int w = 0, h = 0;
		if (!update_pictures_here() || sscanf(par_text(p), "%d %dx%d", &p->pic, &w, &h) != 3 || w <= 0 || h <= 0) return;
		p->w = w / 2;
		p->h = h / 2;
		++K.pars;
		return;
	}
	++K.pars;
	p->lines = bold(kind) ? bold_wrap(par_text(p), TEXT_W, NULL) : look_wrapped_lines(par_text(p), kind == P_POINT ? TEXT_W - POINT_IN : TEXT_W);
	p->h = p->lines * LOOK_LINE;
}

/* each page's paragraphs stacked, in order: each one's top, the page's height */
static void stack(void) {
	for (int i = 0; i < K.pages; ++i) K.pg[i].h = GAP;
	for (int i = 0; i < K.pars; ++i) {
		Par *p = &K.par[i];
		if (p->page < 0) continue;
		p->y = K.pg[p->page].h;
		K.pg[p->page].h += p->h + (p->kind == P_POINT ? 2 : GAP) + (p->kind == P_TAGLINE ? 4 : 0);
	}
}

/* The changes cut into paragraphs and onto pages: the cover's (the
 * tagline and the summary), then a page each heading; a section's name
 * stands over its pages, and heads one of its own where its text comes
 * before any heading in it */
static void lay_out(void) {
	const char *changes = update_changes();
	snprintf(K.text, sizeof K.text, "%s", changes[0] ? changes : update_word(UW_BOX_NONE));
	K.pars = K.pages = 0;
	int section = -1, page = -1;
	bool pending = false;
	for (char *s = K.text; s && K.pars < PARS_MAX - 2; ) {
		char *next = strchr(s, '\n');
		if (next) *next++ = 0;
		int skip, kind = kind_of(s, &skip), at = (int)(s - K.text);
		s = next;
		if (!K.text[at + skip]) continue;
		if (kind == P_SECTION) {
			add(at, skip, kind, -1);
			section = K.pars - 1;
			pending = true;
			continue;
		}
		bool cover = kind == P_TAGLINE || kind == P_SUMMARY;
		if ((kind == P_HEADING || page < 0 || (pending && !cover)) && K.pages < PAGES_MAX) {
			page = K.pages++;
			K.pg[page] = (Page){ section, 0 };
			if (kind != P_HEADING && pending) add(K.par[section].at, K.par[section].skip, P_HEADING, page);
			pending = false;
		}
		add(at, skip, kind, page);
	}
	stack();
}

/* ---- the page's picture ---- */

static void picture_drop(void) {
	if (K.full) SDL_DestroyTexture(K.full);
	if (K.half) SDL_DestroyTexture(K.half);
	K.full = K.half = NULL;
	K.shown = -1;
	K.zoom = false;
}

/* the shown page's picture, NULL where it has none */
static const Par *page_picture(void) {
	for (int i = 0; i < K.pars; ++i)
		if (K.par[i].page == K.page && K.par[i].kind == P_PICTURE) return &K.par[i];
	return NULL;
}

static SDL_Texture *texture_of(const uint32_t *px, int w, int h) {
	SDL_Texture *t = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, w, h);
	if (t) SDL_UpdateTexture(t, NULL, px, w * 4);
	return t;
}

/* `px` (w x h) at half scale, each pixel the mean of the four it stands for */
static uint32_t *halved(const uint32_t *px, int w, int h) {
	int hw = w / 2, hh = h / 2;
	uint32_t *out = hw > 0 && hh > 0 ? malloc((size_t)hw * hh * sizeof *out) : NULL;
	for (int y = 0; out && y < hh; ++y)
		for (int x = 0; x < hw; ++x) {
			const uint32_t *a = px + (2 * y) * w + 2 * x, *b = a + w;
			uint32_t c = 0xFF000000u;
			for (int s = 0; s < 24; s += 8) c |= (((a[0] >> s & 255) + (a[1] >> s & 255) + (b[0] >> s & 255) + (b[1] >> s & 255) + 2) / 4) << s;
			out[y * hw + x] = c;
		}
	return out;
}

/* The shown page's picture unpacked, once it has come */
static void picture_sync(void) {
	const Par *p = page_picture();
	int w, h;
	uint32_t *px;
	if (!p || p->pic == K.shown || !update_picture(p->pic, &w, &h, &px)) return;
	picture_drop();
	uint32_t *half = halved(px, w, h);
	K.full = texture_of(px, w, h);
	K.half = half ? texture_of(half, w / 2, h / 2) : NULL;
	free(px);
	free(half);
	K.shown = p->pic;
	K.full_w = w;
	K.full_h = h;
}

/* ---- the QR code ---- */

static void code_drop(void) {
	if (K.code) SDL_DestroyTexture(K.code);
	K.code = NULL;
	K.coding = false;
}

static void code_make(void) {
	static uint8_t m[QR_MAX * QR_MAX];
	char url[160];
	if (!update_release_page(url, sizeof url)) return;
	int n = qr_make(url, m);
	if (!n) return;
	int side = (n + 2 * CODE_QUIET) * CODE_K;
	uint32_t *px = malloc((size_t)side * side * sizeof *px);
	if (!px) return;
	for (int y = 0; y < side; ++y)
		for (int x = 0; x < side; ++x) {
			int mx = x / CODE_K - CODE_QUIET, my = y / CODE_K - CODE_QUIET;
			bool dark = mx >= 0 && my >= 0 && mx < n && my < n && m[my * n + mx];
			px[y * side + x] = dark ? 0xFF000000u : 0xFFFFFFFFu;
		}
	K.code = texture_of(px, side, side);
	K.code_side = side;
	free(px);
}

/* The release page's code shown, made the first time: false where there is
 * none (no page, or an address too long for a code) */
static bool code_show(void) {
	if (!K.code) code_make();
	K.coding = K.code != NULL;
	return K.coding;
}

/* ---- the box ---- */

static void open_box(bool first) {
	K.shown = -1;
	K.open = true;
	K.first = first;
	K.view = N_NEWS;
	K.t = K.page = K.scroll = 0;
	picture_drop();
	code_drop();
	update_pictures_want();
	lay_out();
	/* (the finger that opened it presses nothing more) */
	touch_release();
}

void news_box_offer(void) {
	if (!K.open && !options_shown() && update_box_due()) open_box(true);
}

/* Poll only while the box is shown. Hiding it must never launch a
 * package installer over a game the player has gone on to start. */
static void status_sync(void) {
	UpdateState s = update_state();
	if (s == UPDATE_GETTING) K.view = N_PROGRESS;
	else if (s == UPDATE_FAILED) K.view = N_FAILED;
	else if (s == UPDATE_READY) K.view = N_READY;
	else if (s == UPDATE_DOWNLOADED) {
		if (K.view == N_NEWS) K.view = N_SAVED;
		else if (K.view == N_PROGRESS) {
			K.view = update_press() ? N_SAVED : N_NO_INSTALLER;
			audio_sfx(SFX_CONFIRM);
		}
	}
}

bool news_box_open(void) {
	UpdateState s = update_state();
	if (s == UPDATE_IDLE) return false;
	open_box(false);
	if (s == UPDATE_FAILED) {
		K.view = N_PROGRESS;
		update_press();
	}
	status_sync();
	return true;
}

bool news_box_shown(void) { return K.open; }

void news_box_describe(FILE *f) {
	static const char *const states[] = { [UPDATE_IDLE] = "none", [UPDATE_FOUND] = "found", [UPDATE_GETTING] = "getting", [UPDATE_FAILED] = "failed",
		[UPDATE_READY] = "ready", [UPDATE_DOWNLOADED] = "downloaded" };
	static const char *const views[] = { "notes", "browser", "browser-failed", "copied", "copy-failed",
		"progress", "failed", "installing", "saved", "installer-failed" };
	if (!update_here()) return;
	fprintf(f, "update %s\n", states[update_state()]);
	if (update_state() != UPDATE_IDLE) fprintf(f, "newversion %s\n", update_version());
	/* (what the last update came to, and the box's QR code) */
	if (update_installed()[0]) fprintf(f, "updated %s\n", update_installed());
	if (update_missed()[0]) fprintf(f, "missed %s\n", update_missed());
	if (K.open) fprintf(f, "updatecode %s\nupdateview %s\n", K.coding ? "shown" : "hidden", views[K.view]);
	if (update_state() == UPDATE_DOWNLOADED) fprintf(f, "package %s\n", update_package_name());
	if (update_state() == UPDATE_FAILED) {
		static const char *const why[] = { "transfer", "write", "check", "missing" };
		fprintf(f, "updatefailure %s\n", why[update_failure()]);
	}
}

/* The right button or Back. Only leaving the box remembers the offer.
 * A hidden transfer is still visible on Options' first line. */
static void leave_box(void) {
	if (browser()) {
		K.view = N_NEWS;
	} else {
		update_box_done();
		K.open = false;
		picture_drop();
		code_drop();
		if (K.first && busy()) options_open_update();
	}
	audio_sfx(SFX_CANCEL);
}

static void copy_link(void) {
	char url[160];
	bool ok = update_release_page(url, sizeof url) && SDL_SetClipboardText(url) == 0;
	K.view = ok ? N_COPIED : N_NO_COPY;
	audio_sfx(ok ? SFX_CONFIRM : SFX_ERROR);
}

/* One action for A, Start and a tap, including the fallback after a
 * desktop request and a retry without leaving the box. */
static void act(void) {
	if (busy()) return;
	UpdateWay way = update_way();
	bool ok;
	if (browser() || way == UPDATE_WAY_RELEASES) ok = code_show();
	else if (way == UPDATE_WAY_PAGE) {
		ok = update_press();
		K.view = ok ? N_SITE : N_NO_SITE;
	} else if (K.view == N_SAVED || K.view == N_NO_INSTALLER) {
		ok = update_press();
		K.view = ok ? N_SAVED : N_NO_INSTALLER;
	} else if (way == UPDATE_WAY_INSTALL || way == UPDATE_WAY_DEB) {
		K.view = N_PROGRESS;
		ok = update_press();
		status_sync();
	} else {
		leave_box();
		return;
	}
	audio_sfx(ok ? SFX_SELECT : SFX_ERROR);
}

static int scroll_most(void) {
	int h = K.pages ? K.pg[K.page].h : 0;
	return h > VIEW_H ? h - VIEW_H : 0;
}

static void scroll_by(int by) {
	int most = scroll_most(), s = K.scroll + by;
	s = s < 0 ? 0 : s > most ? most : s;
	if (s != K.scroll) audio_sfx(SFX_CURSOR);
	K.scroll = s;
}

static void turn(int by) {
	int p = K.page + by;
	if (p < 0 || p >= K.pages) return;
	K.page = p;
	K.scroll = 0;
	audio_sfx(SFX_CURSOR);
}

void news_box_update(void) {
	if (!K.open) return;
	status_sync();
	if (K.view == N_NEWS) picture_sync();
	if (++K.t < BOX_WAIT) return;
	uint32_t pr = P.menu_pressed, rep = P.menu_repeat;
	/* (a picture or the code whole: any of the buttons back to the page) */
	if (K.zoom || K.coding) {
		if (pr & (BTN_A | BTN_B | BTN_SELECT | BTN_START)) {
			K.zoom = K.coding = false;
			audio_sfx(SFX_CANCEL);
		}
		return;
	}
	if (pr & BTN_B) { leave_box(); return; }
	if (pr & (BTN_A | BTN_START)) { act(); return; }
	if (browser() && (pr & BTN_SELECT)) copy_link();
	if (K.view != N_NEWS) return;
	if ((pr & BTN_SELECT) && K.full && page_picture()) {
		K.zoom = true;
		audio_sfx(SFX_SELECT);
		return;
	}
	if (rep & (BTN_UP | BTN_DOWN)) scroll_by(rep & BTN_UP ? -LOOK_LINE : LOOK_LINE);
	if (rep & (BTN_LEFT | BTN_RIGHT | BTN_L | BTN_R)) turn(rep & (BTN_LEFT | BTN_L) ? -1 : 1);
}

bool news_box_back(void) {
	if (!K.open) return false;
	if (K.zoom || K.coding) {
		K.zoom = K.coding = false;
		return true;
	}
	leave_box();
	return true;
}

/* The left button's action, UW_COUNT for a single right button. */
static UpdateWord action_word(void) {
	if (busy()) return UW_COUNT;
	if (K.view == N_FAILED) return UW_BTN_RETRY;
	if (K.view == N_SAVED || K.view == N_NO_INSTALLER) return UW_BTN_OPEN;
	if (browser()) return UW_BTN_CODE;
	switch (update_way()) {
	case UPDATE_WAY_INSTALL: return UW_BTN_UPDATE;
	case UPDATE_WAY_DEB: return UW_BTN_DOWNLOAD;
	case UPDATE_WAY_PAGE: return UW_BTN_SITE;
	case UPDATE_WAY_RELEASES: return UW_BTN_CODE;
	default: return UW_COUNT;
	}
}

static UpdateWord back_word(void) {
	if (busy()) return UW_BTN_HIDE;
	if (browser()) return UW_BTN_BACK;
	if (K.view != N_NEWS) return UW_BTN_CLOSE;
	return action_word() == UW_COUNT ? UW_OK : UW_BTN_LATER;
}

static int buttons(void) { return action_word() == UW_COUNT ? 1 : 2; }

/* the button `b`'s place, from the picture's corner (OK alone at the right) */
static SDL_Rect button_rect(int b) {
	int n = buttons(), x = n == 1 ? CORE_W - WIN_X - BUTTON_W : (CORE_W - n * BUTTON_W - (n - 1) * BUTTON_GAP) / 2;
	return (SDL_Rect){ x + b * (BUTTON_W + BUTTON_GAP), BUTTON_Y, BUTTON_W, LOOK_PILL_H };
}

void news_box_tap(int x, int y) {
	if (!K.open || K.t < BOX_WAIT) return;
	if (K.zoom || K.coding) {
		K.zoom = K.coding = false;
		return;
	}
	if (y >= LOOK_BAND_H && y < WIN_Y && x >= CORE_W / 2) {
		if (browser()) copy_link();
		else if (K.view == N_NEWS && K.full && page_picture()) { K.zoom = true; audio_sfx(SFX_SELECT); }
		return;
	}
	for (int b = 0; b < buttons(); ++b) {
		SDL_Rect r = button_rect(b);
		if (x < r.x || x >= r.x + r.w || y < r.y - 2 || y >= r.y + r.h + 2) continue;
		if (b == 0 && !busy()) act();
		else leave_box();
		return;
	}
	if (K.view != N_NEWS) return;
	/* (the window's left third a page back, its right third on, between them a scroll down) */
	if (y < WIN_Y || y >= WIN_Y + WIN_H) return;
	if (x < CORE_W / 3) turn(-1);
	else if (x >= 2 * CORE_W / 3) turn(1);
	else scroll_by(scroll_most() > K.scroll ? VIEW_H - LOOK_LINE : -K.scroll);
}

/* ---- the picture ---- */

/* a bold paragraph's lines from its top `y` in the page, those in view */
static void bold_draw(const Par *p, SDL_Rect f, int y, bool centre, SDL_Color c) {
	char lines[BOLD_LINES][BOLD_LEN];
	int n = bold_wrap(par_text(p), TEXT_W, lines);
	for (int i = 0; i < n; ++i) {
		int ly = y + i * LOOK_LINE;
		if (ly < 0 || ly + TEXT_H > VIEW_H) continue;
		text_draw(centre ? f.x + f.w / 2 : f.x + TEXT_IN, f.y + ly, lines[i], c, centre ? TEXT_CENTER : TEXT_LEFT);
	}
}

/* a thin paragraph's lines in view, from its top `y` in the page */
static void thin_draw(const Par *p, SDL_Rect f, int y, int in, SDL_Color c) {
	int first = y < 0 ? (-y + LOOK_LINE - 1) / LOOK_LINE : 0, last = p->lines;
	while (last > first && y + last * LOOK_LINE > VIEW_H) --last;
	if (last <= first) return;
	LookLines at = { f.x + TEXT_IN + in, f.y + y + first * LOOK_LINE, TEXT_W - in, first, last - first, c, LOOK_SHADE };
	look_wrapped_from(par_text(p), &at);
}

/* the page's picture at half scale, the part in view; its room, until it comes */
static void picture_draw(const Par *p, SDL_Rect f, int y) {
	int top = y < 0 ? -y : 0, bottom = y + p->h > VIEW_H ? VIEW_H - y : p->h;
	if (bottom <= top) return;
	SDL_Rect dst = { f.x + (f.w - p->w) / 2, f.y + y + top, p->w, bottom - top };
	if (!K.half || K.shown != p->pic) {
		fill_rect(dst.x, dst.y, dst.w, dst.h, rgba(16, 40, 72, 255));
		return;
	}
	SDL_Rect src = { 0, top, p->w, bottom - top };
	SDL_RenderCopy(P.renderer, K.half, &src, &dst);
}

static void page_draw(SDL_Rect f) {
	for (int i = 0; i < K.pars; ++i) {
		const Par *p = &K.par[i];
		if (p->page != K.page) continue;
		int y = p->y - K.scroll;
		if (y + p->h <= 0 || y >= VIEW_H) continue;
		switch (p->kind) {
		case P_PICTURE: picture_draw(p, f, y); break;
		case P_TAGLINE: bold_draw(p, f, y, true, LOOK_PANEL_GOLD); break;
		case P_HEADING: case P_SECTION: bold_draw(p, f, y, false, LOOK_PANEL_GOLD); break;
		case P_POINT:
			if (y >= 0 && y + LOOK_LINE <= VIEW_H) look_pointer(f.x + TEXT_IN, f.y + y + 1, 3, false, LOOK_GOLD);
			thin_draw(p, f, y, POINT_IN, LOOK_TEXT);
			break;
		default: thin_draw(p, f, y, 0, LOOK_TEXT); break;
		}
	}
}

/* over the window: the section's name, and the page's number between the
 * PET's arrows where there are more */
static void head_draw(int x0, int y0) {
	const Page *pg = &K.pg[K.page];
	char s[64];
	if (pg->section >= 0) snprintf(s, sizeof s, "%s", par_text(&K.par[pg->section]));
	else snprintf(s, sizeof s, "%s v%s", update_word(UW_BOX_NEWS), update_version());
	for (char *c = s; *c; ++c) *c = (char)(*c >= 'a' && *c <= 'z' ? *c - 32 : *c);
	int start = x0 + WIN_X + 2, end = x0 + WIN_X + WIN_W - 2;
	if (K.pages > 1) {
		char count[24];
		snprintf(count, sizeof count, "%d/%d", K.page + 1, K.pages);
		int w = look_caps_width(count), r = end - 6;
		look_caps(r - w, y0 + HEAD_Y + 1, count, LOOK_TEXT, LOOK_SHADE);
		if (K.page > 0) look_pointer(r - w - 8, y0 + HEAD_Y, 4, true, LOOK_ADJUST);
		if (K.page + 1 < K.pages) look_pointer(r + 3, y0 + HEAD_Y, 4, false, LOOK_ADJUST);
		end = r - w - 12;
	}
	if (K.full && page_picture()) {
		const char *label = update_word(UW_BOX_PICTURE);
		control_tag(end, y0 + HEAD_Y, BTN_SELECT, label);
		end -= control_tag_width(BTN_SELECT, label) + 3;
	}
	if (start + look_caps_width(s) <= end) look_caps(start, y0 + HEAD_Y + 1, s, LOOK_PANEL_GOLD, LOOK_SHADE);
	else {
		s[(end - start) / 4] = 0;
		minifont_draw(start, y0 + HEAD_Y + 1, s, LOOK_PANEL_GOLD, 1);
	}
}

static void buttons_draw(int x0, int y0) {
	UpdateWord action = action_word(), back = back_word();
	if (back == UW_OK) {
		UpdateWord note = update_way() == UPDATE_WAY_ITCH ? UW_BOX_ITCH : update_way() == UPDATE_WAY_STORE ? UW_BOX_STORE : UW_BOX_RELEASES;
		look_text(x0 + WIN_X + 2, y0 + BUTTON_Y + 2, update_word(note), LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	}
	for (int b = 0; b < buttons(); ++b) {
		SDL_Rect r = button_rect(b);
		r.x += x0;
		r.y += y0;
		bool primary = action != UW_COUNT && b == 0;
		/* (STATUS's pills; the action NaviCust's green RUN!, as BN6 marks its one action) */
		if (primary && K.t >= BOX_WAIT) look_button(r.x, r.y, r.w - 1, r.h - 1);
		else look_pill(r.x, r.y, r.w);
		char label[48];
		snprintf(label, sizeof label, "%s: %s", controls_word(primary || back == UW_OK ? BTN_A : BTN_B),
			update_word(primary ? action : back));
		look_text(r.x + r.w / 2, r.y + 1, label, LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
	}
}

static UpdateWord status_note(void) {
	switch (K.view) {
	case N_SITE: return UW_PAGE_HELP;
	case N_NO_SITE: return UW_PAGE_FALLBACK;
	case N_COPIED: return UW_PAGE_PASTE;
	case N_NO_COPY: return UW_PAGE_SCAN;
	case N_FAILED:
		if (update_failure() == UPDATE_MISSING) return UW_FAIL_MISSING;
		if (update_failure() == UPDATE_CHECK) return UW_FAIL_CHECK;
		if (update_failure() == UPDATE_WRITE) return UW_FAIL_WRITE;
		return UW_FAIL_TRANSFER;
	case N_READY: return UW_READY_NOTE;
	case N_SAVED: return UW_DEB_READY;
	case N_NO_INSTALLER: return UW_DEB_OPEN;
	default:
		if (update_way() == UPDATE_WAY_DEB) return UW_DEB_GETTING;
		return update_starts_again() ? UW_GETTING_NOTE : UW_GETTING_END_NOTE;
	}
}

static void status_draw(int x0, int y0) {
	static const UpdateWord titles[] = {
		[N_SITE] = UW_PAGE_SENT, [N_NO_SITE] = UW_PAGE_FAILED, [N_COPIED] = UW_LINK_COPIED, [N_NO_COPY] = UW_LINK_FAILED,
		[N_PROGRESS] = UW_DOWNLOADING, [N_FAILED] = UW_STOPPED, [N_READY] = UW_INSTALLING,
		[N_SAVED] = UW_DEB_SAVED, [N_NO_INSTALLER] = UW_DEB_SAVED
	};
	if (browser()) control_tag(x0 + WIN_X + WIN_W - 2, y0 + HEAD_Y, BTN_SELECT, update_word(UW_COPY_LINK));
	char s[64];
	snprintf(s, sizeof s, "%s v%s", update_word(UW_GET), update_version());
	look_caps(x0 + WIN_X + 2, y0 + HEAD_Y + 1, s, LOOK_PANEL_GOLD, LOOK_SHADE);
	SDL_Rect f = look_window(x0 + WIN_X, y0 + WIN_Y, WIN_W, WIN_H, 0, false);
	int x = f.x + 7, y = f.y + 8, w = f.w - 14;
	text_draw(x, y, update_word(titles[K.view]), LOOK_PANEL_GOLD, TEXT_LEFT);
	y += 20;
	if (K.view == N_PROGRESS) {
		int percent = update_percent();
		snprintf(s, sizeof s, "%d%%", percent);
		look_text(x + w, y - 20, s, LOOK_TEXT, LOOK_SHADE, TEXT_RIGHT);
		SDL_Rect bar = look_slot(x, y, w, 10);
		fill_rect(bar.x, bar.y, bar.w * percent / 100, bar.h, LOOK_GREEN_HI);
		y += 17;
	} else if (K.view == N_SAVED || K.view == N_NO_INSTALLER) {
		look_caps(x, y + 3, update_package_name(), LOOK_EDGE_HI, LOOK_SHADE);
		y += 16;
	}
	look_wrapped(update_word(status_note()), x, y, w, (f.y + f.h - y) / LOOK_LINE, LOOK_TEXT, LOOK_SHADE);
	buttons_draw(x0, y0);
}

void news_box_draw(void) {
	if (!K.open || !K.pages) return;
	int x0 = P.core_x, y0 = P.core_y;
	/* (the release page's QR code whole, over all, the words under it) */
	if (K.coding && K.code) {
		fill_rect(x0, y0, CORE_W, CORE_H, BLACK);
		int top = y0 + (CORE_H - K.code_side - CODE_UNDER) / 2;
		SDL_Rect dst = { x0 + (CORE_W - K.code_side) / 2, top, K.code_side, K.code_side };
		SDL_RenderCopy(P.renderer, K.code, NULL, &dst);
		look_text(x0 + CORE_W / 2, top + K.code_side + 4, update_word(UW_CODE_NOTE), LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
		return;
	}
	/* (a picture whole, over all, at the game's own scale) */
	if (K.zoom && K.full) {
		fill_rect(x0, y0, CORE_W, CORE_H, BLACK);
		SDL_Rect dst = { x0 + (CORE_W - K.full_w) / 2, y0 + (CORE_H - K.full_h) / 2, K.full_w, K.full_h };
		SDL_RenderCopy(P.renderer, K.full, NULL, &dst);
		return;
	}
	pet_panel_draw(x0, y0, update_word(UW_BOX_TITLE));
	if (K.view != N_NEWS) {
		status_draw(x0, y0);
		return;
	}
	bool long_page = scroll_most() > 0;
	head_draw(x0, y0);
	SDL_Rect f = look_window(x0 + WIN_X, y0 + WIN_Y, WIN_W, WIN_H, 0, long_page);
	page_draw(f);
	if (long_page) look_scroll((SDL_Rect){ x0 + WIN_X, y0 + WIN_Y, WIN_W, WIN_H }, 0, K.scroll, VIEW_H, K.pg[K.page].h);
	buttons_draw(x0, y0);
	look_fade_in(x0, y0, CORE_W, CORE_H, K.t);
}
