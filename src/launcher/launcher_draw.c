/* The launcher's layout and picture (launcher_state.h). One PET window
 * at any size. Always keep the action and what it needs in view, even
 * with no game font yet. */
#include "launcher_state.h"

#include <stdio.h>
#include <string.h>

#include "controls_prompt.h"
#include "game.h"
#include "launcher_art.h"
#include "launcher_roms.h"
#include "launcher_share.h"
#include "launcher_share_text.h"
#include "pick.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "rom.h"
#include "second_frame.h"
#include "startup.h"

#define HEAD_H 20
#define FRAME 4         /* the body's green and cyan round it */
#define PAD 4
#define GAP 3
#define CAPTION_H 9
#define BUTTON_H 16
#define LINE PIXFONT_LINE

static SDL_Color none(void) { return (SDL_Color){ 0, 0, 0, 0 }; }
static SDL_Color ink_shade(void) { return rgba(0, 49, 74, 255); }

/* ---- the layout ---- */

/* The saves' line as lines `w` wide: the first as it is (a desktop's path,
 * cut at its start where it is long: its end says where), the rest of a
 * phone's wrapped to two lines at most; how many */
static int saves_split(int w, char lines[3][96]) {
	const char *nl = strchr(L.saves, '\n');
	int len = nl ? (int)(nl - L.saves) : (int)strlen(L.saves), n = 1;
	if (len > 95) snprintf(lines[0], 96, "Saves: ...%.85s", L.saves + len - 85);
	else snprintf(lines[0], 96, "%.*s", len, L.saves);
	if (nl) n += pixfont_wrap(nl + 1, w, 1, lines + 1, 2);
	char *first = lines[0];
	while (pixfont_width(first, 1) > w && strlen(first) > 14) {
		memmove(first + 10, first + 14, strlen(first + 14) + 1);
		memcpy(first + 7, "...", 3);
	}
	return n;
}

/* A short portrait screen has room for a label beside each cartridge.
 * At 160 x 240 this leaves three lines for the result and both buttons. */
static int carts_h(const LauncherLayout *lay, int n) {
	int h = art_cart_h(lay->size);
	if (lay->rows) return n * h + (n - 1) * 2;
	return (lay->upright ? n : 1) * (h + 2 + CAPTION_H) + (lay->upright ? n - 1 : 0) * GAP;
}

static void place_carts(LauncherLayout *lay, int n, SDL_Rect box) {
	int cw = art_cart_w(lay->size), ch = art_cart_h(lay->size);
	int gap = (box.w - n * cw) / (n + 1);
	for (int s = 0; s < n; ++s) {
		if (lay->rows) {
			lay->cart[s] = (SDL_Rect){ box.x, box.y, cw, ch };
			lay->caption[s] = (SDL_Rect){ box.x + cw + GAP, box.y, box.w - cw - GAP, ch };
			box.y += ch + 2;
		} else if (lay->upright) {
			lay->cart[s] = (SDL_Rect){ box.x + (box.w - cw) / 2, box.y, cw, ch };
			lay->caption[s] = (SDL_Rect){ box.x, box.y + ch + 2, box.w, CAPTION_H };
			box.y += ch + 2 + CAPTION_H + GAP;
		} else {
			int x = box.x + gap + s * (cw + gap);
			lay->cart[s] = (SDL_Rect){ x, box.y, cw, ch };
			lay->caption[s] = (SDL_Rect){ x - gap / 2, box.y + ch + 2, cw + gap, CAPTION_H };
			int half = pixfont_width(slot_caption(s, CAPTION_FULL), 1) / 2, mid = x + cw / 2;
			lay->brief |= mid - half < box.x || mid + half > box.x + box.w;
			if (s) lay->brief |= half + pixfont_width(slot_caption(s - 1, CAPTION_FULL), 1) / 2 + 3 > cw + gap;
		}
	}
}

/* PLAY with the second button beside it, or under it on an upright
 * screen; the copy from another device a row of its own over them */
static int buttons_h(const LauncherLayout *lay, bool alt, bool copy) {
	bool tall = lay->upright && !lay->rows;
	return tall ? BUTTON_H + 4 + (alt + copy) * (BUTTON_H + 9) : BUTTON_H + copy * (BUTTON_H + 4);
}

static void buttons_at(LauncherLayout *lay, SDL_Rect box, bool alt, bool copy) {
	bool tall = lay->upright && !lay->rows;
	if (copy) {
		lay->copy = (SDL_Rect){ box.x, box.y, box.w, tall ? BUTTON_H + 4 : BUTTON_H };
		box.y += tall ? BUTTON_H + 9 : BUTTON_H + 4;
	}
	if (tall) {
		lay->play = (SDL_Rect){ box.x, box.y, box.w, BUTTON_H + 4 };
		if (alt) lay->alt = (SDL_Rect){ box.x, box.y + BUTTON_H + 9, box.w, BUTTON_H + 4 };
	} else if (alt) {
		int bw = (box.w - 6) / 2;
		lay->play = (SDL_Rect){ box.x + box.w - bw, box.y, bw, BUTTON_H };
		lay->alt = (SDL_Rect){ box.x, box.y, bw, BUTTON_H };
	} else lay->play = (SDL_Rect){ box.x + box.w / 6, box.y, box.w - box.w / 3, BUTTON_H };
}

void launcher_layout(LauncherLayout *lay) {
	memset(lay, 0, sizeof *lay);
	int st, sl, sb, sr;
	platform_safe_edges(&st, &sl, &sb, &sr);
	int w = P.w - sl - sr, h = P.h - st - sb;
	lay->upright = h > w;
	lay->head = (SDL_Rect){ sl, st, w, HEAD_H };
	lay->body = (SDL_Rect){ sl + FRAME, st + HEAD_H + FRAME, w - 2 * FRAME, h - HEAD_H - 2 * FRAME };
	int iw = lay->body.w - 2 * PAD, ih = lay->body.h - 2 * PAD, ix = lay->body.x + PAD, iy = lay->body.y + PAD;
	int n = SLOTS;
	bool alt = roms_missing() ? L.kinds != 0 : share_here(), copy = copy_view()->state != COPY_NONE;
	int bh = buttons_h(lay, alt, copy);
	lay->rows = lay->upright && carts_h(lay, n) + 2 * GAP + 3 * LINE + bh > ih;
	if (lay->rows) bh = buttons_h(lay, alt, copy);
	char lines[3][96];
	int saves = saves_split(iw, lines);
	/* Make the instructions fit before growing the cartridges. */
	int room = ih - 2 * GAP - bh;
	if (!lay->rows) {
		for (int size = CART_LARGE; size > CART_COMPACT; --size) {
			if (!lay->upright && iw < n * art_cart_w(size) + (n + 1) * GAP) continue;
			lay->size = size;
			if (carts_h(lay, n) + 3 * LINE + GAP + saves * LINE <= room) break;
			lay->size = CART_COMPACT;
		}
	}
	int ch = carts_h(lay, n);
	room -= ch;
	lay->note_lines = room >= 3 * LINE ? 3 : room >= 2 * LINE ? 2 : 1;
	room -= lay->note_lines * LINE;
	while (saves && GAP + saves * LINE > room) --saves;
	if (saves) room -= GAP + saves * LINE;
	int y = iy + room / 4;
	place_carts(lay, n, (SDL_Rect){ ix, y, iw, ch });
	y += ch + GAP + (room - room / 4) / 3;
	lay->note = (SDL_Rect){ ix, y, iw, lay->note_lines * LINE };
	if (saves) lay->saves = (SDL_Rect){ ix, y + lay->note.h + GAP, iw, saves * LINE };
	buttons_at(lay, (SDL_Rect){ ix, iy + ih - bh - room / 5, iw, bh }, alt, copy);
}

/* ---- the picture ---- */

/* Count the verified cartridges. Give the available action its bound key on the right. */
static void heading(SDL_Rect hd, bool check) {
	const char *title = launcher_word(check ? W_CHECK : W_TITLE);
	int tx = hd.x + 8, ty = hd.y + (HEAD_H - 7) / 2;
	look_title(tx, ty, title, LOOK_PAGE);
	int ready = 0;
	for (int i = 0; i < SLOTS; ++i) ready += roms_have(i);
	char count[32];
	snprintf(count, sizeof count, "%d/%d %s", ready, SLOTS, launcher_word(W_READY));
	int sx = tx + look_title_width(title) + 7;
	art_chip(sx, hd.y + 4, count, LOOK_NAVY_LO, PET_WHITE, false);
	sx += art_chip_width(count, false) + HEAD_H - 2;
	if (sx < hd.x + hd.w - 4) look_stripes(sx, hd.y, hd.x + hd.w - 4, HEAD_H);
}


/* The band and the frame: BN6's PET screens' (pet_look.h), as second_frame.c draws them */
static void frame(const LauncherLayout *lay) {
	SDL_Rect hd = lay->head, b = lay->body;
	fill_rect(0, 0, P.w, P.h, LOOK_GREEN);
	fill_rect(0, 0, P.w, hd.y + hd.h, LOOK_BAND);
	heading(hd, lay->check);
	/* the body: a window's raised edge (light, then blue) and its cyan band round the navy */
	SDL_Rect band[4] = { { b.x - 1, b.y - 1, b.w + 2, 1 }, { b.x - 1, b.y + b.h, b.w + 2, 1 }, { b.x - 1, b.y, 1, b.h }, { b.x + b.w, b.y, 1, b.h } };
	SDL_Rect light[2] = { { b.x - 1, b.y - 2, b.w + 2, 1 }, { b.x - 2, b.y - 1, 1, b.h + 2 } }, dark[2] = { { b.x - 1, b.y + b.h + 1, b.w + 2, 1 }, { b.x + b.w + 1, b.y - 1, 1, b.h + 2 } };
	fill_rects(band, 4, LOOK_EDGE);
	fill_rects(light, 2, LOOK_EDGE_HI);
	fill_rects(dark, 2, LOOK_EDGE_LO);
	fill_rect(b.x, b.y, b.w, b.h, LOOK_NAVY);
}

/* the drop of a cartridge just in: from above, slowing; and its label's flash */
static int drop(int slot, int room, int *flash) {
	int k = L.filled_at[slot] < 0 ? 99 : L.t - L.filled_at[slot];
	*flash = k < 12 ? 200 - k * 16 : 0;
	int height = room < 20 ? room : 20;
	return k < 10 && height > 0 ? -(10 - k) * (10 - k) * height / 100 : 0;
}

static void cartridge_or_spot(const LauncherLayout *lay, int slot, int tick) {
	SDL_Rect r = lay->cart[slot];
	bool lit = !lay->check && L.focus == slot;
	if (!r.w) return;
	if (roms_have(slot)) {
		/* The label stays inside its row, clear of the header and the
		 * preceding cartridge's caption even in the smallest layout. */
		int room = lay->upright && slot ? (lay->rows ? 2 : GAP) : r.y - lay->body.y - 1;
		int flash = 0, dy = lay->check ? 0 : drop(slot, room, &flash);
		SDL_Rect at = { r.x, r.y + dy, r.w, r.h };
		if (lit) art_cursor(r, L.t);
		art_cartridge(slot, at, lay->size, flash);
		/* READY on its foot, at the right */
		const char *ready = launcher_word(W_READY);
		int cw = art_chip_width(ready, true);
		art_chip(at.x + at.w - cw - 3, at.y + at.h - CHIP_H - 1, ready, rgba(16, 140, 82, 255), PET_WHITE, true);
		return;
	}
	bool busy = !lay->check && pick_busy() && (L.busy_slot == slot || L.busy_slot == FOCUS_ALT);
	art_open_spot(r, tick / 6, lit || lay->check);
	int cx = r.x + r.w / 2;
	/* (a compact spot's pieces closer: the plus, the name and the word one under another) */
	int mid = lay->size == CART_COMPACT ? r.y + 20 : r.y + r.h / 2;
	art_plus(cx, mid - (lay->size == CART_COMPACT ? 11 : 12), lit ? PET_GOLD : PET_CYAN_HI);
	pixfont_draw(cx, mid - 3, slot_short(slot), lit ? PET_WHITE : PET_CYAN_HI, ink_shade(), PIXFONT_CENTER, 2);
	/* Keep the requirement visible under the cursor too. */
	const CopyView *copy = copy_view();
	bool coming = copy->state == COPY_COMING && copy->slot == slot;
	if (coming) {
		/* (the ROM on its way: how much of it is here along the spot's foot) */
		fill_rect(r.x + 4, r.y + r.h - 4, r.w - 8, 2, LOOK_NAVY_LO);
		fill_rect(r.x + 4, r.y + r.h - 4, (r.w - 8) * copy->part / 100, 2, PET_GOLD);
	}
	busy |= copy_busy();
	LauncherWord w = coming ? W_COPYING : busy ? W_WAITING : W_NEEDED;
	char word[32];
	snprintf(word, sizeof word, "%s%s", launcher_word(w), busy ? &"..."[2 - (L.t / 12) % 3] : "");
	pixfont_draw(cx, r.y + r.h - (lay->size == CART_COMPACT ? 11 : 13), word, PET_GOLD, ink_shade(), PIXFONT_CENTER, 1);
}

static void captions(const LauncherLayout *lay) {
	for (int s = 0; s < SLOTS; ++s) {
		SDL_Rect c = lay->caption[s];
		bool have = roms_have(s);
		if (!c.w) continue;
		SDL_Color ink = have || L.focus == s ? PET_WHITE : PET_CYAN_HI;
		char lines[3][96];
		const char *caption = slot_caption(s, lay->brief ? CAPTION_BRIEF : CAPTION_FULL);
		if (!lay->rows && pixfont_width(caption, 1) > c.w) caption = slot_caption(s, CAPTION_LEAST);
		int n = pixfont_wrap(caption, c.w, 1, lines, lay->rows ? 3 : 1);
		int y = lay->rows ? c.y + (c.h - n * LINE) / 2 : c.y + 1;
		for (int i = 0; i < n; ++i)
			pixfont_draw(c.x + c.w / 2, y + i * LINE, lines[i], ink, ink_shade(), PIXFONT_CENTER, 1);
	}
}

static void note(const LauncherLayout *lay) {
	char text[1100], lines[4][96];
	int kind;
	launcher_cursor_note(text, sizeof text, &kind);
	SDL_Color c = kind == NOTE_GOOD ? rgba(140, 255, 150, 255) : kind == NOTE_BAD ? rgba(255, 170, 40, 255) : rgba(214, 244, 255, 255);
	int most = lay->note_lines < 3 ? lay->note_lines : 3, n = pixfont_wrap(text, lay->note.w, 1, lines, most + 1);
	/* (more than there is room for: the last line shown ends in "...") */
	if (n > most) {
		n = most;
		char *last = lines[n - 1];
		size_t k = strlen(last);
		while (k > 0 && pixfont_width(last, 1) + pixfont_width("...", 1) > lay->note.w) last[--k] = 0;
		snprintf(last + k, 96 - k, "...");
	}
	for (int i = 0; i < n; ++i) pixfont_draw(lay->note.x, lay->note.y + i * LINE, lines[i], c, ink_shade(), PIXFONT_LEFT, 1);
}

static void buttons(const LauncherLayout *lay) {
	bool play = launcher_target() == FOCUS_PLAY, taking = copy_busy();
	if (lay->copy.w) {
		char label[64];
		copy_button_text(copy_view()->name, label, sizeof label);
		if (pixfont_width(label, 1) > lay->copy.w - 6) snprintf(label, sizeof label, "%s", launcher_word(W_COPY));
		art_button(lay->copy, taking ? launcher_word(W_CANCEL) : label, !taking, L.focus == FOCUS_COPY, false, false);
	}
	if (play && lay->alt.w) {
		art_button(lay->alt, launcher_word(share_on() ? W_STOP_SHARING : W_SHARE), false, L.focus == FOCUS_ALT, false, false);
	} else if (lay->alt.w) {
		LauncherWord w = L.kinds & PICK_FILES ? W_FILES : L.kinds & PICK_FOLDER ? W_FOLDER : W_LOOK_AGAIN;
		art_button(lay->alt, launcher_word(w), false, L.focus == FOCUS_ALT, pick_busy() || taking, false);
	}
	LauncherWord w = play ? (L.from_title ? W_DONE : W_PLAY) :
		L.kinds & PICK_FILE ? W_CHOOSE_FILES : L.kinds & PICK_FOLDER ? W_FOLDER : W_LOOK_AGAIN;
	art_button(lay->play, launcher_word(w), !lay->copy.w, L.focus == FOCUS_PLAY, pick_busy() || (taking && !play), play && !L.from_title);
}

static void lines_under(const LauncherLayout *lay) {
	char lines[3][96];
	int n = lay->saves.h ? saves_split(lay->saves.w, lines) : 0;
	for (int i = 0; i < n && (i + 1) * LINE <= lay->saves.h; ++i)
		pixfont_draw(lay->saves.x, lay->saves.y + i * LINE, lines[i], PET_DIM, ink_shade(), PIXFONT_LEFT, 1);
}

void launcher_draw_all(const LauncherLayout *lay) {
	frame(lay);
	for (int s = 0; s < SLOTS; ++s) cartridge_or_spot(lay, s, L.t);
	captions(lay);
	note(lay);
	buttons(lay);
	lines_under(lay);
	/* (the quit prompt, where there is no game font to say it in yet) */
	if (P.quit_prompt > 0 && !R.data) {
		const char *q = quit_words(P.quit_pad);
		int qw = pixfont_width(q, 1) + 16;
		fill_rect((P.w - qw) / 2, P.h / 2 - 10, qw, 20, rgba(0, 0, 0, 220));
		pixfont_draw(P.w / 2, P.h / 2 - 3, q, PET_WHITE, none(), PIXFONT_CENTER, 1);
	}
}

/* The box under the cartridges where another device has the ROMs: its
 * line, and A's and B's part in it */
static void check_copy(int x, int y, int w, const char *ended) {
	char text[128], two[2][96];
	bool busy = copy_busy();
	if (*ended && !busy) snprintf(text, sizeof text, "%s", ended);
	else copy_note(text, sizeof text);
	int n = pixfont_wrap(text, w - 30, 1, two, 2);
	for (int i = 0; i < n; ++i) pixfont_draw(x + 15, y + 120 + i * LINE, two[i], busy ? PET_WHITE : PET_GOLD, ink_shade(), PIXFONT_LEFT, 1);
	const char *away = launcher_word(busy ? W_CANCEL : W_QUIT);
	control_tag(x + w - 15, y + 140, BTN_B, away);
	if (!busy) control_tag(x + w - 23 - control_tag_width(BTN_B, away), y + 140, BTN_A, launcher_word(W_COPY));
}

/* No picker on this system. Keep the cartridges and their status, with
 * the editions, file types and destination in place of the picker. */
void launcher_draw_check(int tick, char note_lines[][96], int count, const char *ended) {
	int st, sl, sb, sr;
	platform_safe_edges(&st, &sl, &sb, &sr);
	int w = P.w - sl - sr, x = sl, y = P.core_y, cx = x + w / 2;
	if (w < CORE_W) { x = P.core_x; w = CORE_W; cx = x + w / 2; }
	LauncherLayout lay = {
		.check = true, .size = CART_COMPACT,
		.head = { x, y, w, HEAD_H },
		.body = { x + FRAME, y + HEAD_H + FRAME, w - FRAME * 2, CORE_H - HEAD_H - FRAME * 2 },
	};
	frame(&lay);
	int gap = (w - SLOTS * CART_COMPACT_W) / (SLOTS + 1);
	bool copy = copy_view()->state != COPY_NONE;
	if (copy) count = 0;
	for (int s = 0; s < SLOTS; ++s) {
		int mid = cx + (s - 1) * (CART_COMPACT_W + gap);
		lay.cart[s] = (SDL_Rect){ mid - CART_COMPACT_W / 2, y + 29, CART_COMPACT_W, CART_COMPACT_H };
		cartridge_or_spot(&lay, s, tick);
		for (int i = 0; i < 2; ++i)
			pixfont_draw(mid, y + 81 + i * LINE, slot_check_line(s, i), PET_WHITE, ink_shade(), PIXFONT_CENTER, 1);
		if (count) continue;
		const char *ext = slot_check_line(s, 2);
		art_chip(mid - art_chip_width(ext, false) / 2, y + 103, ext, LOOK_NAVY_LO, PET_CYAN_HI, false);
	}
	int top = count ? 104 : copy ? 116 : 119;
	if (copy) {
		look_box(x + 8, y + top, w - 16, 152 - top, LOOK_NAVY_LO);
		check_copy(x, y, w, ended);
		return;
	}
	look_box(x + 8, y + top, w - 16, 152 - top, LOOK_NAVY_LO);
	if (count) {
		for (int i = 0; i < count; ++i)
			pixfont_draw(cx, y + 108 + (3 - count) * 5 + i * LINE, note_lines[i], PET_WHITE, ink_shade(), PIXFONT_CENTER, 1);
		pixfont_draw(x + 15, y + 141, launcher_word(W_REPLACE), PET_GOLD, ink_shade(), PIXFONT_LEFT, 1);
	} else {
		pixfont_draw(x + 15, y + 125, *ended ? ended : launcher_word(W_RESTART), PET_WHITE, ink_shade(), PIXFONT_LEFT, 1);
		pixfont_draw(x + 15, y + 137, note_lines[0], PET_GOLD, ink_shade(), PIXFONT_LEFT, 1);
	}
	control_tag(x + w - 15, y + (count ? 141 : 137), BTN_B, launcher_word(W_QUIT));
}
