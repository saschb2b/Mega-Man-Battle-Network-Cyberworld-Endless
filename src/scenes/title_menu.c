/* title_menu.h. BN6's title has NEW GAME and CONTINUE and nothing more:
 * RUNS, NAVI LOG and OPTIONS are set from their letters and PRESS START's (letters.h), read
 * from the player's ROM the first time the menu is drawn. Saves and ROMs
 * live in Options' Game page (with L and R still working as shortcuts),
 * keeping the title screen free of corner key clutter. */
#include "title_menu.h"

#include <stdio.h>
#include <string.h>

#include "achievement_view.h"
#include "controls.h"
#include "game.h"
#include "gfx.h"
#include "letters.h"
#include "minifont.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "rom.h"
#include "run_files.h"
#include "update.h"

#define T (R.layout->title)
#define ROW_X 88          /* the rows' left, BN6's */
#define ARROW_X 73        /* the arrow's */
#define PILL_X 167        /* clear of the adjacent rows' bevels */
#define PROMPT_Y 120      /* centre of the prompt's band */
#define PROMPT_HALF 65
#define ROW_HALF 53
#define WORD_W 64         /* a word's pixels across, at most */
#define WORD_H 16
#define LETTERS_FILL 1    /* the title's letters' colour in their palettes */
#define PRESS_SHADE 2     /* PRESS START's shade in its palette, */
#define MENU_SHADE 3      /* ... the menu's in its */
#define PRESS_W 128       /* PRESS START: four OBJs of 32x16 from tile 1 */
#define CONTINUE_W 80     /* CONTINUE: 32x16, 32x16 and 16x16 from tile 55 */
#define NEW_GAME 35
#define CONTINUE 55
#define SHADOW rgba(4, 8, 18, 220)

int title_menu_rows(bool has_save) { return has_save ? 5 : 3; }

/* The letters sit nine pixels down in their 16-pixel objects. */
static int row_mid(int row, int rows) { return rows == 3 ? 100 + 17 * row : 97 + 13 * row; }

/* The title's text tile n (its OBJ tile n: the block's first is 1) */
static uint32_t text_tile(int n) { return gfx_lz_ref(T.text_tiles) + 4 + (uint32_t)(n - 1) * 32; }

/* OBJs of `w[i]` x 2 tiles side by side from tile `first`, as colour
 * indices; false where a tile is missing */
static bool strip(int first, const int *w, int n, uint8_t *px, int width) {
	int x0 = 0;
	for (int o = 0; o < n; ++o) {
		for (int t = 0; t < 2 * w[o]; ++t) {
			const uint8_t *b = gfx_tile_bytes(text_tile(first + t));
			if (!b) return false;
			int tx = x0 + (t % w[o]) * 8, ty = (t / w[o]) * 8;
			for (int y = 0; y < 8; ++y)
				for (int x = 0; x < 8; ++x) px[(ty + y) * width + tx + x] = (uint8_t)(b[y * 4 + x / 2] >> (x & 1 ? 4 : 0) & 15);
		}
		x0 += 8 * w[o];
		first += 2 * w[o];
	}
	return true;
}

/* A word in the menu's palette, its width; 0 where the letters are not
 * the ones read (PRESS START cut into 10, CONTINUE into 8) */
static int menu_word(const char *label, uint32_t argb[WORD_H][WORD_W]) {
	static uint8_t press[WORD_H][PRESS_W], cont[WORD_H][CONTINUE_W], start[WORD_H][CONTINUE_W], word[WORD_H][WORD_W];
	static const int press_w[] = { 4, 4, 4, 4 }, cont_w[] = { 4, 4, 2 };
	if (!strip(1, press_w, 4, &press[0][0], PRESS_W) || !strip(CONTINUE, cont_w, 3, &cont[0][0], CONTINUE_W)) return 0;
	LetterStrip p = { &press[0][0], PRESS_W, WORD_H, LETTERS_FILL }, c = { &cont[0][0], CONTINUE_W, WORD_H, LETTERS_FILL };
	LetterStrip game = { &start[0][0], CONTINUE_W, WORD_H, LETTERS_FILL };
	if (!strip(NEW_GAME, cont_w, 3, &start[0][0], CONTINUE_W)) return 0;
	int at[16][2];
	if (letters_cut(&p, at, 16) != 10 || letters_cut(&c, at, 16) != 8) return 0;
	uint8_t from_press[16] = { 0 }, from_cont[16] = { 0 };
	from_press[LETTERS_FILL] = from_cont[LETTERS_FILL] = LETTERS_FILL;
	from_press[PRESS_SHADE] = from_cont[MENU_SHADE] = MENU_SHADE;
	/* (PRESS START stands higher in its OBJs than the menu's words) */
	int dy = letters_top(&c) - letters_top(&p);
	const char *cont_letters = "CONTINUE", *press_letters = "PRESSSTART";
	memset(word, 0, sizeof word);
	LetterWord w = { &word[0][0], WORD_W, WORD_H };
	int x = 0;
	for (; *label && x >= 0; ++label) {
		const char *letter = strchr(cont_letters, *label);
		/* The title strips lack V and L. Set these two strokes at
		 * CONTINUE's height with its fill and drop shadow. */
		static const uint8_t v[] = { 99, 99, 99, 99, 99, 54, 54, 28, 28 };
		static const uint8_t l[] = { 48, 48, 48, 48, 48, 48, 48, 63, 63 };
		if (*label == ' ') x += 3;
		else if (*label == 'V' || *label == 'L')
			x = letters_shape(&w, x, letters_top(&c), *label == 'V' ? (LetterShape){ v, 7, 9 } : (LetterShape){ l, 6, 9 }, LETTERS_FILL, MENU_SHADE);
		else if (*label == 'G') x = letters_put(&game, 3, &w, x, 0, from_cont);
		else if (letter) x = letters_put(&c, (int)(letter - cont_letters), &w, x, 0, from_cont);
		else {
			letter = strchr(press_letters, *label);
			if (!letter) return 0;
			x = letters_put(&p, (int)(letter - press_letters), &w, x, dy, from_press);
		}
	}
	if (x <= 0) return 0;
	const uint8_t *pal = R.data + T.menu_pal;
	for (int y = 0; y < WORD_H; ++y)
		for (int i = 0; i < WORD_W; ++i)
			argb[y][i] = word[y][i] ? bgr555((uint16_t)(pal[word[y][i] * 2] | pal[word[y][i] * 2 + 1] << 8)) : 0;
	return x;
}

typedef struct {
	SDL_Texture *tex;
	int w;
	bool tried;
	unsigned gen;
} MenuWord;

/* Both labels use the same strips from the player's ROM. */
static int word_row(MenuWord *word, const char *label, int x, int y) {
	if (word->tried && word->gen != lcd_canvas_gen()) {
		if (word->tex) SDL_DestroyTexture(word->tex);
		*word = (MenuWord){ 0 };
	}
	if (!word->tried) {
		word->tried = true;
		word->gen = lcd_canvas_gen();
		static uint32_t argb[WORD_H][WORD_W];
		word->w = menu_word(label, argb);
		lcd_canvas_pixels(&argb[0][0], WORD_H * WORD_W);
		if (word->w) word->tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, word->w, WORD_H);
		if (word->tex) {
			SDL_SetTextureBlendMode(word->tex, SDL_BLENDMODE_BLEND);
			SDL_UpdateTexture(word->tex, NULL, argb, WORD_W * 4);
		}
	}
	if (!word->tex) {
		text_draw(x, y + 2, label, WHITE, TEXT_LEFT);
		return text_width(label);
	}
	SDL_Rect d = { x, y, word->w, WORD_H };
	SDL_RenderCopy(P.renderer, word->tex, NULL, &d);
	return word->w;
}

/* The prompt's two traces feed the ends of the band. Pulse the light
 * along them, leaving the lettering steady even at the dimmest point. */
static void traces(int mid, int y, int frame, bool pressed) {
	int step = pressed ? 32 : frame % 80;
	for (int side = -1; side <= 1; side += 2) {
		int x = mid + side * (PROMPT_HALF + 15);
		fill_rect(x - 20, y - 1, 41, 3, SHADOW);
		fill_rect(x - 20, y, 41, 1, LOOK_SHADE);
		fill_rect(x + side * 20 - 2, y - 2, 5, 5, LOOK_NAVY_LO);
		fill_rect(x + side * 20 - 1, y - 1, 3, 3, LOOK_EDGE);
		if (step <= 36) {
			int dot = x + side * (20 - step);
			fill_rect(dot - 2, y, 5, 1, LOOK_EDGE_HI);
			fill_rect(dot - 1, y - 1, 3, 3, LOOK_GOLD);
			fill_rect(dot, y, 1, 1, WHITE);
		}
	}
}

/* A dark inset in the PET's pointed pill. Its bevel lights on the press,
 * then the same band narrows around the row that will take the next one. */
static void band(int x, int y, int half, int h, bool lit) {
	for (int r = -h; r <= h; ++r) {
		int d = r < 0 ? -r : r;
		int w = half - d;
		SDL_Color edge = r <= 0 ? LOOK_EDGE_HI : LOOK_EDGE_LO;
		if (lit) edge = r <= 0 ? WHITE : LOOK_GOLD;
		fill_rect(x - w - 1, y + r + 1, 2 * w + 3, 1, SHADOW);
		fill_rect(x - w, y + r, 2 * w + 1, 1, edge);
		if (d == h) continue;
		SDL_Color body = r < 0 ? rgba(16, 74, 107, 255) : rgba(8, 41, 74, 255);
		if (lit) body = r < 0 ? LOOK_GREEN_LO : LOOK_NAVY;
		fill_rect(x - w + 2, y + r, 2 * w - 3, 1, body);
	}
}

/* CONTINUE's PET count pill. Leave room inside the rim for descenders.
 * The small font fits even a ten-digit layer without moving the menu. */
static void continue_pill(const TitleMenu *m, int x, int y, bool active) {
	if (!m->has_save) return;
	char buf[24];
	if (m->dive) snprintf(buf, sizeof buf, "Weekly L%d", m->saved_depth);
	else if (!m->saved_depth) snprintf(buf, sizeof buf, "Unavailable");
	else if (m->saved_home && m->saved_depth < 1000) snprintf(buf, sizeof buf, "%02d Home L%d", m->slot, m->saved_depth);
	else snprintf(buf, sizeof buf, "%02d L%d", m->slot, m->saved_depth);
	int tw = look_text_width(buf);
	int room = CORE_W - PILL_X - 10;
	bool compact = tw > room;
	if (compact) tw = pixfont_width(buf, 1);
	bool small = tw > room;
	int pw = (small ? minifont_width(buf, 1) : tw) + 8, ph = 17;
	SDL_Color rim = active ? rgba(173, 255, 189, 255) : LOOK_EDGE;
	SDL_Color fg = active ? rgba(215, 255, 224, 255) : LOOK_TEXT;
	/* 1px drop shadow, then rounded-corner navy pill with 1px rim */
	fill_rect(x + 1, y + 2, pw, ph - 2, SHADOW);
	fill_rect(x + 2, y + ph, pw - 2, 1, SHADOW);
	fill_rect(x + 1, y, pw - 2, 1, rim);
	fill_rect(x + 1, y + ph - 1, pw - 2, 1, rim);
	fill_rect(x, y + 1, 1, ph - 2, rim);
	fill_rect(x + pw - 1, y + 1, 1, ph - 2, rim);
	fill_rect(x + 1, y + 1, pw - 2, ph - 2, LOOK_NAVY);
	if (small) minifont_draw(x + 4, y + 6, buf, fg, 1);
	else if (compact) pixfont_draw(x + 4, y + 4, buf, fg, LOOK_SHADE, PIXFONT_LEFT, 1);
	else look_text(x + 4, y + 2, buf, fg, LOOK_SHADE, TEXT_LEFT);
}

void title_menu_draw(int x0, int y0, const TitleMenu *m) {
	uint32_t text = text_tile(0);
	int rows = title_menu_rows(m->has_save);
	int mid = row_mid(m->cursor, rows);
	int left = m->frame < 0 ? -m->frame : 0;
	int dy = (PROMPT_Y - mid) * left * left / (TITLE_LIFT_FRAMES * TITLE_LIFT_FRAMES);
	int extra = (PROMPT_HALF - ROW_HALF) * left / TITLE_LIFT_FRAMES;
	y0 += dy;
	band(x0 + CORE_W / 2, y0 + mid, ROW_HALF + extra, left > 8 ? 9 : rows == 5 ? 7 : 8, left > 10);
	/* Open out from the chosen row. The arrow arrives on the first frame
	 * that will accept input, also when coming straight back from SAVES. */
	if (left) {
		int reach = (TITLE_LIFT_FRAMES - left) * 2;
		SDL_Rect clip = { x0, y0 + mid - reach, CORE_W, 2 * reach + 1 };
		gfx_clip(&clip);
	}
	/* NEW GAME (tiles 35-54) and CONTINUE (55-74): 32x16, 32x16, 16x16 */
	for (int i = 0; i < (m->has_save ? 2 : 1); ++i) {
		uint32_t first = i == 0 ? NEW_GAME : CONTINUE;
		int y = y0 + row_mid(i, rows) - 9;
		rom_tiles(text + first * 32, T.menu_pal, x0 + ROW_X, y, 4, 2, 0);
		rom_tiles(text + (first + 8) * 32, T.menu_pal, x0 + ROW_X + 32, y, 4, 2, 0);
		rom_tiles(text + (first + 16) * 32, T.menu_pal, x0 + ROW_X + 64, y, 2, 2, 0);
	}
	static MenuWord runs, navi_log, options;
	if (m->has_save) {
		int y = y0 + row_mid(TITLE_RUNS_ROW, rows);
		word_row(&runs, "RUNS", x0 + ROW_X + 6, y - 9);
		char used[12];
		snprintf(used, sizeof used, "%d/%d", m->count, PERSONAL_RUNS);
		pixfont_draw(x0 + ROW_X + 39, y - 4, used, m->cursor == TITLE_RUNS_ROW ? LOOK_GREEN_HI : LOOK_EDGE_HI,
			LOOK_NAVY_LO, PIXFONT_LEFT, 1);
	}
	int emblem_y = y0 + row_mid(rows - 2, rows) - 9;
	int emblem_w = word_row(&navi_log, "NAVI LOG", x0 + ROW_X + 7, emblem_y);
	if (achievement_count(true)) look_new(x0 + ROW_X + 11 + emblem_w, emblem_y + 6, "NEW");
	int opt_y = y0 + row_mid(rows - 1, rows) - 9;
	int opt_x = x0 + ROW_X + 10;
	int opt_w = word_row(&options, "OPTIONS", opt_x, opt_y);
	if (update_version()[0]) look_new(opt_x + opt_w + 4, opt_y + 6, "NEW");
	continue_pill(m, x0 + PILL_X, y0 + row_mid(1, rows) - 8, m->cursor == 1);
	if (left) { gfx_clip(NULL); return; }
	/* the arrow cycles three frames, 6 frames each */
	int f = (m->frame / 6) % 3;
	rom_tiles(T.arrow + (uint32_t)f * 4 * 32, T.arrow_pal, x0 + ARROW_X, y0 + mid - 8, 2, 2, 0);
}

void title_prompt_draw(int x0, int y0, int frame, bool pressed) {
	int mid = x0 + CORE_W / 2, y = y0 + PROMPT_Y;
	traces(mid, y, frame, pressed);
	band(mid, y, PROMPT_HALF, 9, pressed);
	if (controls_keyboard_only()) {
		text_draw(mid, y - 7, "PRESS ANY KEY", WHITE, TEXT_CENTER);
		return;
	}
	uint32_t text = text_tile(0);
	for (int i = 0; i < 4; ++i) rom_tiles(text + (uint32_t)(1 + i * 8) * 32, T.text_pal, x0 + 52 + i * 32, y - 8, 4, 2, 0);
	rom_tiles(text + 33u * 32, T.text_pal, x0 + 180, y - 8, 1, 2, 0);
}

void title_note_draw(int x0, int y0, const char *s, int alpha) {
	int w = look_title_width(s);
	SDL_Color ink = rgba(200, 236, 255, alpha);
	fill_rect(x0, y0, CORE_W, 9, rgba(0, 16, 40, alpha * 4 / 5));
	fill_rect(x0, y0 + 9, CORE_W, 1, rgba(66, 198, 231, alpha * 3 / 4));
	if (w <= CORE_W - 6) {
		look_title(x0 + (CORE_W - w) / 2, y0 + 1, s, ink);
		return;
	}
	/* Keep both ends of a notice even with a long cloud build name. */
	char short_note[60];
	if (minifont_width(s, 1) > CORE_W - 4) {
		snprintf(short_note, sizeof short_note, "%.28s...%s", s, s + strlen(s) - 28);
		s = short_note;
	}
	minifont_draw_centered(x0 + CORE_W / 2, y0 + 2, s, ink, 1);
}
