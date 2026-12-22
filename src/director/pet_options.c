/* pet_options.h. BN6's menu labels are pictures, a strip of 9 x 2 tiles
 * each, and none says Options or Forms: each word is set from their own
 * letters (letters.h), read from the player's ROM as the core starts (a
 * Japanese BN6's in kana drawn here), into a copy of the labels' tiles that
 * the PET's load list points at, the columns Options takes more than Comm
 * after them; Forms' and Colours' five
 * columns each for the rows BN6 never draws, kept here for the menu's picture alone
 * (pet_menu_frame.c), out of the video memory, where tile 0x2FF is BN6's
 * blank (docs/rom/pet-and-second-screen.md, the PET menu's labels). */
#include "pet_options.h"

#include <string.h>

#include "audio.h"
#include "bn6.h"
#include "claims.h"
#include "emu.h"
#include "letters.h"
#include "options.h"
#include "rom.h"
#include "navi_log.h"
#include "text.h"

#define TILE 32
#define LW (BN6_PET_LABEL_W * 8)   /* a label's pixels across */
#define LH 16                      /* ... and down */
#define COLS 5                     /* the label's tile columns the word takes, from its second (its first the edge) */
#define ADDED 2                    /* the tiles past BN6's: Options' fifth column (its fourth too in a Japanese BN6, whose labels are 77 tiles) */
#define FORMS_TILES (2 * COLS)     /* Forms' word's tiles, its top row then its bottom: ours, never loaded */
#define FORMS_FIRST (BN6_PET_LABEL_FIRST + BN6_PET_LABEL_COUNT + ADDED)   /* the numbers Forms' map gives them, past the copy's (pet_options_forms_tile) */
#define LOOKS_FIRST (FORMS_FIRST + FORMS_TILES)   /* ... and Colours', after them */
#define NAVI_LOG_FIRST (LOOKS_FIRST + FORMS_TILES)
#define FORMS_INK BN6_PET_LABEL_INK_NEXT   /* its letters' colour: the one after the eight rows' (the menu sets it, pet_menu_frame.c) */
#define SAVE 7                     /* the label Forms' is made on: Save's, its last row's */
#define VRAM_LABELS 0x0600D340u    /* where the load list puts them: BN6_PET_LABEL_FIRST in BG character block 2 */
#define VRAM_BLANK 0x0600DFE0u     /* tile 0x2FF, zero: BG0's every entry on the Chip Folder's screens (docs/rom/), so no added tile reaches it */
#define BLOCK ((BN6_PET_LABEL_COUNT + ADDED) * TILE)
#define CHIPFOLDER 0
#define MEGAMAN 3

_Static_assert(VRAM_LABELS + BLOCK <= VRAM_BLANK, "the added tiles stop short of BN6's blank tile");
_Static_assert(FREE_PET_OPTIONS + BLOCK <= FREE_PET_OPTIONS_END, "the labels' copy fits its region");

/* Options in the labels' letters, Comm's C closed into the O; Forms in
 * them; and the letters each label is cut into, as Gregar's are */
typedef struct { uint8_t entry, letter; bool closed; } Pick;
static const Pick picks[] = {
	{ BN6_PET_ENTRY_COMM, 0, true },     /* (Comm's C) */
	{ CHIPFOLDER, 3, false },            /* p */
	{ BN6_PET_ENTRY_STATUS, 1, false },  /* t */
	{ CHIPFOLDER, 2, false },            /* i */
	{ BN6_PET_ENTRY_COMM, 1, false },    /* o */
	{ MEGAMAN, 6, false },               /* n */
	{ BN6_PET_ENTRY_STATUS, 5, false },  /* s */
};
static const Pick forms_picks[] = {
	{ CHIPFOLDER, 4, false },            /* F */
	{ BN6_PET_ENTRY_COMM, 1, false },    /* o */
	{ CHIPFOLDER, 9, false },            /* r */
	{ BN6_PET_ENTRY_COMM, 2, false },    /* m */
	{ BN6_PET_ENTRY_STATUS, 5, false },  /* s */
};
static const Pick emblem_picks[] = {
	{ MEGAMAN, 3, false }, { SAVE, 2, false }, { CHIPFOLDER, 2, false },  /* avi */
	{ BN6_PET_ENTRY_LIBRARY, 0, false }, { BN6_PET_ENTRY_COMM, 1, false }, { MEGAMAN, 2, false },  /* Log */
};
static const Pick looks_picks[] = {
	{ CHIPFOLDER, 0, false },            /* C */
	{ BN6_PET_ENTRY_COMM, 1, false },    /* o */
	{ CHIPFOLDER, 6, false },            /* l */
	{ BN6_PET_ENTRY_COMM, 1, false },    /* o */
	{ BN6_PET_ENTRY_STATUS, 4, false },  /* u */
	{ CHIPFOLDER, 9, false },            /* r */
	{ BN6_PET_ENTRY_STATUS, 5, false },  /* s */
};
static const struct { uint8_t entry, letters; } cuts[] = {
	{ CHIPFOLDER, 10 }, { MEGAMAN, 7 }, { BN6_PET_ENTRY_COMM, 4 }, { BN6_PET_ENTRY_STATUS, 6 },
};

/* The words of a Japanese BN6, whose labels are kana: drawn here to their
 * measure, strokes two wide down and one across, a voicing over them */
static const char kana_options[] = "オプション", kana_forms[] = "フォーム", kana_log[] = "ナビログ", kana_looks[] = "カラー";
#define KANA_TOP 3
#define KANA_ROWS 9
static const struct { const char *letter, *rows; } kana[] = {
	{ "オ", "...... ...... ...##. ###### ..###. .####. ##.##. ...##. ..##.." },
	{ "プ", ".....#. ....#.# ######. ...##.. ...##.. ...##.. ...##.. ..##... .##...." },
	{ "シ", "..... ..... #..## #..## ...## #..## #..## ..##. ###.." },
	{ "ョ", ".... .... .... .... #### ..## #### ..## ####" },
	{ "ン", "..... ..... ##..# .#.## ...## ...## ..##. .###. ###.." },
	{ "フ", "..... ..... ##### ...## ...## ...## ..##. ..##. .##.." },
	{ "ォ", "..... ..... ..... ..... ..##. ##### .###. #.##. ..##." },
	{ "ー", "..... ..... ..... ..... ..... ##### ..... ..... ....." },
	{ "ム", "...... ...... ..##.. ..##.. .##... .##.#. ##..## ###### ....##" },
	{ "カ", "...... ...... .##... ###### .##.## .##.## .##.## ##..## #..##." },
	{ "ラ", "..... ..... .#### ..... ##### ...## ...## ..##. .##.." },
	{ "ナ", "...... ...... ..##.. ..##.. ###### ..##.. ..##.. .##... ##...." },
	{ "ビ", "...#.# ...#.# ##.... ##..## #####. ##.... ##.... ##..## .####." },
	{ "ロ", "...... ...... ###### ##..## ##..## ##..## ##..## ##..## ######" },
	{ "グ", "...#.# ...#.# #####. ##.##. ##.##. ...##. ...##. ..##.. .##..." },
};

static bool installed;
static int tiles;                                  /* BN6's labels' tiles, as its load list counts them */
static uint16_t forms_map[2 * BN6_PET_LABEL_W];   /* Forms' tile entries, Save's with the word's columns */
static uint8_t forms_tiles[FORMS_TILES][TILE];     /* ... the word's tiles they name */
static bool looks_set;                             /* Colours' word set (it fits Save's columns) */
static uint16_t looks_map[2 * BN6_PET_LABEL_W];    /* Colours' tile entries, as Forms' */
static uint8_t looks_tiles[FORMS_TILES][TILE];
static uint16_t emblem_map[2 * BN6_PET_LABEL_W];
static uint8_t emblem_tiles[FORMS_TILES][TILE];
static bool shown;      /* Options opened from the PET, until it closes */
static uint32_t hush;   /* the keys held as it closed, kept from the game until let go */

static uint32_t entry_map(int entry) { return rom_u32(rom_off(BN6_PET_LABEL_MAPS) + 4u * (uint32_t)entry); }

/* Label `entry`'s pixels through its tile entries; false where they are
 * not the labels' tiles */
static bool label_px(int entry, uint8_t px[LH][LW]) {
	uint32_t map = entry_map(entry);
	if (!rom_is_ptr(map)) return false;
	for (int k = 0; k < 2 * BN6_PET_LABEL_W; ++k) {
		uint16_t e = rom_u16(rom_off(map) + 2u * (uint32_t)k);
		int t = (e & 0x3FF) - BN6_PET_LABEL_FIRST;
		if (t < 0 || t >= tiles || (e & 0xC00)) return false;
		const uint8_t *src = R.data + rom_off(BN6_PET_LABEL_TILES) + (uint32_t)t * TILE;
		int cx = k % BN6_PET_LABEL_W, cy = k / BN6_PET_LABEL_W;
		for (int y = 0; y < 8; ++y)
			for (int x = 0; x < 8; ++x) px[cy * 8 + y][cx * 8 + x] = (uint8_t)(src[y * 4 + x / 2] >> (x & 1 ? 4 : 0) & 15);
	}
	return true;
}

static uint8_t ink(int entry) { return (uint8_t)(BN6_PET_LABEL_INK + (entry == BN6_PET_ENTRY_STATUS ? MEGAMAN : entry)); }

/* Whether each label is cut into the letters read */
static bool cut_as_read(uint8_t labels[][LH][LW]) {
	for (size_t i = 0; i < sizeof cuts / sizeof *cuts; ++i) {
		int at[16][2];
		LetterStrip s = { &labels[cuts[i].entry][0][0], LW, LH, ink(cuts[i].entry) };
		if (letters_cut(&s, at, 16) != cuts[i].letters) return false;
	}
	return true;
}

static void blank_word(uint8_t labels[][LH][LW], int on, uint8_t word[LH][COLS * 8]) {
	for (int y = 0; y < LH; ++y)
		for (int x = 0; x < COLS * 8; ++x) word[y][x] = labels[on][y][BN6_PET_LABEL_BLANK * 8 + x % 8];
}

/* the kana `ch` at column `x`: the next one's column, or -1 */
static int kana_put(LetterWord *w, int x, int ch, uint8_t to) {
	for (size_t i = 0; i < sizeof kana / sizeof *kana; ++i) {
		const char *letter = kana[i].letter;
		if (text_next(&letter) != ch) continue;
		uint8_t rows[KANA_ROWS] = { 0 };
		int width = (int)strcspn(kana[i].rows, " ");
		for (int y = 0; y < KANA_ROWS; ++y)
			for (int k = 0; k < width; ++k) rows[y] = (uint8_t)(rows[y] << 1 | (kana[i].rows[y * (width + 1) + k] == '#'));
		return letters_shape(w, x, KANA_TOP, (LetterShape){ rows, width, KANA_ROWS }, to, BN6_PET_LABEL_SHADE);
	}
	return -1;
}

/* set_word's for a Japanese BN6 */
static bool set_kana(uint8_t labels[][LH][LW], const char *s, int on, uint8_t to, uint8_t word[LH][COLS * 8]) {
	blank_word(labels, on, word);
	LetterWord w = { &word[0][0], COLS * 8, LH };
	int x = 0;
	for (int ch; x >= 0 && (ch = text_next(&s)) != 0;) x = kana_put(&w, x, ch, to);
	return x >= 0;
}

/* A word of `n` picks on label `on`'s blank columns, its letters in
 * colour `to`; false where a letter does not fit */
static bool set_word(uint8_t labels[][LH][LW], const Pick *p, size_t n, int on, uint8_t to, uint8_t word[LH][COLS * 8]) {
	blank_word(labels, on, word);
	LetterWord w = { &word[0][0], COLS * 8, LH };
	int x = 0;
	if (p == emblem_picks) {
		/* NaviLog's leading N is missing from the row labels. */
		static const uint8_t cap[] = { 25, 29, 29, 31, 23, 23, 19 };
		LetterStrip m = { &labels[MEGAMAN][0][0], LW, LH, ink(MEGAMAN) };
		x = letters_shape(&w, 0, letters_top(&m), (LetterShape){ cap, 5, 7 }, to, BN6_PET_LABEL_SHADE);
	}
	for (size_t i = 0; i < n && x >= 0; ++i) {
		int e = p[i].entry;
		LetterStrip s = { &labels[e][0][0], LW, LH, ink(e) };
		uint8_t map[16] = { 0 };
		map[ink(e)] = to;
		map[BN6_PET_LABEL_SHADE] = BN6_PET_LABEL_SHADE;
		x = p[i].closed ? letters_put_closed(&s, p[i].letter, &w, x, to, BN6_PET_LABEL_SHADE) : letters_put(&s, p[i].letter, &w, x, 0, map);
	}
	return x >= 0;
}

/* a tile of the word's column c, row r, as the GBA's 4bpp */
static void word_tile(uint8_t word[LH][COLS * 8], int c, int r, uint8_t *out) {
	for (int y = 0; y < 8; ++y)
		for (int x = 0; x < 8; x += 2)
			out[y * 4 + x / 2] = (uint8_t)(word[r * 8 + y][c * 8 + x] | word[r * 8 + y][c * 8 + x + 1] << 4);
}

static bool bytes_are(uint32_t at, uint8_t a, uint8_t b) { return R.data[rom_off(at)] == a && R.data[rom_off(at) + 1] == b; }

/* the four words as this BN6's labels are lettered: Options, Forms, NaviLog and Colours, which may not fit */
typedef struct { uint8_t options[LH][COLS * 8], forms[LH][COLS * 8], log[LH][COLS * 8], looks[LH][COLS * 8]; } Words;

static bool set_words(uint8_t labels[][LH][LW], Words *w) {
	const int comm = BN6_PET_ENTRY_COMM;
	if (rom_bn6_japanese()) {
		looks_set = set_kana(labels, kana_looks, SAVE, FORMS_INK, w->looks);
		return set_kana(labels, kana_options, comm, ink(comm), w->options) && set_kana(labels, kana_forms, SAVE, FORMS_INK, w->forms) &&
			set_kana(labels, kana_log, SAVE, FORMS_INK, w->log);
	}
	if (!cut_as_read(labels) || !set_word(labels, picks, sizeof picks / sizeof *picks, comm, ink(comm), w->options) ||
		!set_word(labels, forms_picks, sizeof forms_picks / sizeof *forms_picks, SAVE, FORMS_INK, w->forms) ||
		!set_word(labels, emblem_picks, sizeof emblem_picks / sizeof *emblem_picks, SAVE, FORMS_INK, w->log)) return false;
	looks_set = set_word(labels, looks_picks, sizeof looks_picks / sizeof *looks_picks, SAVE, FORMS_INK, w->looks);
	return true;
}

/* Comm's tile entries for the word's columns (its second to its sixth, above and
 * below): its own first, then the blank's, as its eighth has it. How many are
 * its own, -1 where they stand otherwise. */
static int comm_columns(uint16_t entry[2][COLS]) {
	uint32_t at = rom_off(entry_map(BN6_PET_ENTRY_COMM));
	int own = COLS;
	for (int r = 0; r < 2; ++r) {
		uint16_t blank = rom_u16(at + 2u * (uint32_t)(r * BN6_PET_LABEL_W + BN6_PET_LABEL_BLANK));
		int n = 0;
		for (int c = 0; c < COLS; ++c) {
			entry[r][c] = rom_u16(at + 2u * (uint32_t)(r * BN6_PET_LABEL_W + c + 1));
			if (entry[r][c] != blank && n++ != c) return -1;
		}
		if (n < own) own = n;
		else if (n > own) return -1;
	}
	return own;
}

/* a label's tile entries with the word's columns ours, `first` on: Save's but for them */
static void own_map(uint16_t map[2 * BN6_PET_LABEL_W], int first) {
	uint32_t save = rom_off(entry_map(SAVE));
	for (int k = 0; k < 2 * BN6_PET_LABEL_W; ++k) {
		int c = k % BN6_PET_LABEL_W - 1, r = k / BN6_PET_LABEL_W;
		uint16_t e = rom_u16(save + 2u * (uint32_t)k);
		map[k] = c >= 0 && c < COLS ? (uint16_t)((e & ~0x3FF) | (first + r * COLS + c)) : e;
	}
}

bool pet_options_install(void) {
	uint32_t load = rom_off(BN6_PET_LABEL_LOAD), size = rom_u32(rom_off(BN6_PET_LABEL_SIZE));
	if (rom_u32(load) != BN6_PET_LABEL_TILES || rom_u32(rom_off(BN6_PET_LABEL_DEST)) != VRAM_LABELS || size > BN6_PET_LABEL_COUNT * TILE) return false;
	/* (the grey's store to Comm's colour, after its load of Comm's) */
	if (!bytes_are(BN6_PET_GREY_COMM - 2, 0xA2, 0x69) || !bytes_are(BN6_PET_GREY_COMM, 0x11, 0x80)) return false;
	tiles = (int)size / TILE;
	static uint8_t labels[BN6_PET_LABELS][LH][LW];
	for (int e = 0; e < BN6_PET_LABELS; ++e)
		if (!label_px(e, labels[e])) return false;
	uint16_t entry[2][COLS];
	int own = comm_columns(entry), count = tiles + 2 * (COLS - own);
	static Words words;
	if (own < 0 || count > BN6_PET_LABEL_COUNT + ADDED || !set_words(labels, &words)) return false;

	/* the labels' tiles copied, Comm's own columns the word's, the rest of it in tiles after them */
	static uint8_t block[BLOCK];
	memcpy(block, R.data + rom_off(BN6_PET_LABEL_TILES), (size_t)tiles * TILE);
	for (int c = 0; c < COLS; ++c)
		for (int r = 0; r < 2; ++r) {
			if (c >= own) entry[r][c] = (uint16_t)((entry[r][c] & ~0x3FF) | (BN6_PET_LABEL_FIRST + tiles + 2 * (c - own) + r));
			word_tile(words.options, c, r, block + ((entry[r][c] & 0x3FF) - BN6_PET_LABEL_FIRST) * TILE);
			word_tile(words.forms, c, r, forms_tiles[r * COLS + c]);
			word_tile(words.log, c, r, emblem_tiles[r * COLS + c]);
			word_tile(words.looks, c, r, looks_tiles[r * COLS + c]);
		}
	own_map(forms_map, FORMS_FIRST);
	own_map(emblem_map, NAVI_LOG_FIRST);
	own_map(looks_map, LOOKS_FIRST);
	claims_begin("the PET's Options (pet_options.c)");
	emu_write(FREE_PET_OPTIONS, block, (size_t)count * TILE);
	emu_write32(BN6_PET_LABEL_LOAD, FREE_PET_OPTIONS);
	emu_write32(BN6_PET_LABEL_SIZE, (uint32_t)count * TILE);
	for (int r = 0; r < 2; ++r)
		emu_write(entry_map(BN6_PET_ENTRY_COMM) + 2u * (uint32_t)(r * BN6_PET_LABEL_W + own + 1), &entry[r][own], 2u * (uint32_t)(COLS - own));
	/* (lit: the grey's store to its colour a no-op, as Save's is) */
	static const uint8_t nop[] = { 0xC0, 0x46 };
	emu_write(BN6_PET_GREY_COMM, nop, sizeof nop);
	claims_end();
	installed = true;
	return true;
}

bool pet_options_here(void) { return installed; }

bool pet_options_forms_map(uint16_t out[2 * BN6_PET_LABEL_W]) {
	if (installed) memcpy(out, forms_map, sizeof forms_map);
	return installed;
}

bool pet_options_looks_map(uint16_t out[2 * BN6_PET_LABEL_W]) {
	if (installed && looks_set) memcpy(out, looks_map, sizeof looks_map);
	return installed && looks_set;
}

bool pet_navi_log_map(uint16_t out[2 * BN6_PET_LABEL_W]) {
	if (installed) memcpy(out, emblem_map, sizeof emblem_map);
	return installed;
}

void pet_navi_log_open(const EmblemNotice *notice) {
	navi_log_open_notice(FACE_MEGAMAN, notice);
	shown = true;
}

void pet_options_describe(FILE *f) {
	/* (a PET screen of BN6's, or its menu over the map) */
	int mode = emu_read8(emu_read32(BN6_TOOLKIT));
	if (mode != BN6_MODE_SUBMENU && (mode != BN6_MODE_GAME || emu_read8(BN6_GAMESTATE) != BN6_SUB_PET)) return;
	const uint8_t *t = emu_memory(VRAM_BLANK, TILE);
	if (!t) return;
	bool zero = true;
	for (int i = 0; i < TILE; ++i) zero &= !t[i];
	fprintf(f, "blanktile %s\n", zero ? "zero" : "drawn");
}

const uint8_t *pet_options_forms_tile(int n) {
	if (installed && n >= NAVI_LOG_FIRST && n < NAVI_LOG_FIRST + FORMS_TILES) return emblem_tiles[n - NAVI_LOG_FIRST];
	if (installed && looks_set && n >= LOOKS_FIRST && n < LOOKS_FIRST + FORMS_TILES) return looks_tiles[n - LOOKS_FIRST];
	return installed && n >= FORMS_FIRST && n < FORMS_FIRST + FORMS_TILES ? forms_tiles[n - FORMS_FIRST] : NULL;
}

void pet_options_update(void) {
	if (emu_read8(BN6_PET_MENU_TAKEN) != BN6_PET_ENTRY_COMM) return;
	emu_write8(BN6_PET_MENU_TAKEN, 0);
	options_open();
	audio_sfx(SFX_SELECT);
	shown = true;
}

uint32_t pet_options_keys(uint32_t keys) {
	if (shown && !options_shown()) {
		shown = false;
		hush = keys;
	}
	hush &= keys;
	return keys & ~hush;
}
