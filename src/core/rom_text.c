#include "rom_text.h"

#include <string.h>

#include "bn5.h"
#include "bn5_ds.h"
#include "bn6.h"
#include "bn6_chips.h"
#include "rom.h"

/* ---- A string's characters ---- */

int text_next(const char **s) {
	const unsigned char *p = (const unsigned char *)*s;
	for (;;) {
		unsigned c = *p;
		if (c < 0x80) { *s = (const char *)(c ? p + 1 : p); return (int)c; }
		int more = c >= 0xE0 && c < 0xF0 ? 2 : c >= 0xC2 && c < 0xE0 ? 1 : 0, got = 0;
		int ch = (int)(more == 2 ? c & 15 : c & 31);
		for (++p; got < more && (*p & 0xC0) == 0x80; ++got) ch = ch << 6 | (*p++ & 0x3F);
		if (more && got == more) { *s = (const char *)p; return ch; }
	}
}

size_t text_put(char *out, size_t room, int ch) {
	size_t n = ch < 0x80 ? 1 : ch < 0x800 ? 2 : 3;
	if (ch <= 0 || ch > 0xFFFF || n >= room) return 0;
	if (n == 1) out[0] = (char)ch;
	else {
		for (size_t k = n; k-- > 1; ch >>= 6) out[k] = (char)(0x80 | (ch & 0x3F));
		out[0] = (char)((n == 2 ? 0xC0 : 0xE0) | ch);
	}
	out[n] = 0;
	return n;
}

int text_count(const char *s) {
	int n = 0;
	while (text_next(&s)) ++n;
	return n;
}

bool text_wide(const char *s) {
	for (int ch; (ch = text_next(&s)) != 0;)
		if (ch >= 0x80) return true;
	return false;
}

bool text_running(const char *s) {
	for (int ch; (ch = text_next(&s)) != 0;)
		if ((ch >= 0x3001 && ch <= 0x3096) || ch >= 0x4E00) return true;
	return false;
}

/* ---- The Japanese cartridges' codes ----
 * A character of each from the code 0 on, read off its chat font's glyphs;
 * the names, descriptions and dialogue read in them (docs/rom/japan.md, The
 * letters). BN6's marks are the strings' own bytes; \020 a cell without a
 * letter. The engine's two in cells BN6's text leaves alone: '>' and ','. */

#define CODES 0x1C9
#define NONE 020
#define PAIR 0xE000   /* two letters in a cell, from here on: */
static const char pairs[][3] = { "MB", "DS", "V2", "V3", "V4", "V5", "Nu" };
enum { PAIR_DS = PAIR + 1, PAIR_V2, PAIR_V3 };
static const char *pair_of(int ch) { return ch >= PAIR && ch < PAIR + (int)(sizeof pairs / sizeof *pairs) ? pairs[ch - PAIR] : NULL; }

enum { JP_BN6, JP_BN5, JP_BN4, JP_GAMES };

static const char bn6_letters[] =
	" 0123456789ウアイオエケコカクキセサソシステトツタチネ"
	"ノヌナニヒヘホハフミマメムモヤヨユロルリレラン熱斗ワヲギガゲゴグ"
	"ゾジゼズザデドヅダヂベビボバブピパペプポゥァィォェュヴッョャAB"
	"CDEFGHIJKLMNOPQRSTUVWXYZ*-x=:%?+"
	">,ー!\001\002&、。.・;'\"~/()「」\003\004\005\006_z周えおうあい"
	"けくきこかせそすさしつとてたちねのなぬにへふほはひめむみもまゆよ"
	"やるらりろれ\020んをわ研げぐごがぎぜずじぞざでどづだぢべばびぼぶぽ"
	"ぷぴぺぱぅぁぃぉぇゅょっゃabcdefghijklmnopqrs"
	"tuvwxyz容量全木\uE000無現実○×緑道不止彩起父集院一二三四五六"
	"七八陽十百千万脳上下左右手来日目月獣各人入出山口光電気綾科次名前"
	"学校省祐室世界高朗枚野悪路闇大小中自分間系花問究門城王兄化葉行街"
	"屋水見終新桜先生長今了点井子言太属風会性持時勝赤代年火改計画職体"
	"波回外地員正造値合戦川秋原町晴用金郎作数方社攻撃力同武何発少教以"
	"白早暮面組後文字本階明才者向犬々ヶ連射舟戸切土炎伊夫鉄国男天老師"
	"堀杉士悟森霧麻剛垣";

static const char bn4_letters[] =
	" 0123456789アイウエオカキクケコサシスセソタチツテトナ"
	"ニヌネノハヒフヘホマミムメモヤユヨラリルレロワ熱斗ヲンガギグゲゴ"
	"ザジズゼゾダヂヅデドバビブベボパピプペポァィゥェォッャュョヴAB"
	"CDEFGHIJKLMNOPQRSTUVWXYZ*-x=:%?+"
	"\020\020ー!現実&、。.・;'\"~/()「」\uE002\uE003\uE004\uE005\020z周あいうえお"
	"かきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆ"
	"よらりるれろわ研究をんがぎぐげござじずぜぞだぢづでどばびぶべぼぱ"
	"ぴぷぺぽぁぃぅぇぉっゃゅょabcdefghijklmnopqrs"
	"tuvwxyz容量全木\uE000無嵐\020○×駅匠不止彩起父集院一二三四五六"
	"七八陽十百千万脳上下左右手足日目月転各人入出山口光電気助科戸名前"
	"学校省祐室世界舟朗枚野悪路闇大小中自分間村花問異門城王兄帯道行街"
	"屋水見終丁桜先生長今了点井子言太属風会性持時勝赤毎年火改計画休体"
	"波回外地病正造値合戦川秋原町所用金郎作数方社攻撃力同武何発少味以"
	"白早暮面組後文字本階明才者立泉々ヶ連射国綾切土炎伊";

/* (BN5's are BN6's to 0x1B8 but at these runs of codes) */
static const struct { uint16_t code; const char *letters; } bn5_own[] = {
	{ 0x5E, "ぅぁぃぉぇゅょっゃ" }, { 0x80, "\020\020" }, { 0x84, "\004\uE001" }, { 0x94, "\uE002\uE003\uE004\uE005\020\uE006" },
	{ 0xC6, "究" }, { 0xE4, "ABCDEFGHI" }, { 0x112, "尺" }, { 0x12D, "足" }, { 0x131, "玉" }, { 0x13B, "助" }, { 0x147, "燃" },
	{ 0x14A, "島" }, { 0x157, "異" }, { 0x15D, "\020" }, { 0x164, "差" }, { 0x178, "\020" }, { 0x17E, "\020" }, { 0x184, "\020" },
	{ 0x18E, "所" }, { 0x19E, "\020" }, { 0x1AD, "立\020" }, { 0x1B3, "\020綾" },
};

#define KANA_FIRST 0x3041
#define KANA_LAST 0x30FC
static struct {
	bool made;
	uint16_t letter[JP_GAMES][CODES];
	/* BN6's code of a character, -1 for none; the last of two, its small z and x past the cells that only look like them */
	int16_t ascii[128], kana[KANA_LAST - KANA_FIRST + 1];
} jp;

static void letters_at(uint16_t *to, int code, const char *s) {
	for (int ch; code < CODES && (ch = text_next(&s)) != 0; ++code) to[code] = (uint16_t)ch;
}

static void tables_make(void) {
	jp.made = true;
	for (int g = 0; g < JP_GAMES; ++g)
		for (int c = 0; c < CODES; ++c) jp.letter[g][c] = NONE;
	letters_at(jp.letter[JP_BN6], 0, bn6_letters);
	letters_at(jp.letter[JP_BN4], 0, bn4_letters);
	memcpy(jp.letter[JP_BN5], jp.letter[JP_BN6], 0x1B9 * sizeof jp.letter[0][0]);
	for (size_t i = 0; i < sizeof bn5_own / sizeof *bn5_own; ++i) letters_at(jp.letter[JP_BN5], bn5_own[i].code, bn5_own[i].letters);
	memset(jp.ascii, 0xFF, sizeof jp.ascii);
	memset(jp.kana, 0xFF, sizeof jp.kana);
	for (int c = 0; c < CODES; ++c) {
		int ch = jp.letter[JP_BN6][c];
		if (ch < 128 && ch != NONE) jp.ascii[ch] = (int16_t)c;
		else if (ch >= KANA_FIRST && ch <= KANA_LAST) jp.kana[ch - KANA_FIRST] = (int16_t)c;
	}
}

static int jp_letter(int game, int code) {
	if (!jp.made) tables_make();
	return code >= 0 && code < CODES ? jp.letter[game][code] : NONE;
}

/* the Japanese BN6's code of a character */
static int jp_code(int ch) {
	if (!jp.made) tables_make();
	if (ch < 128) return jp.ascii[ch];
	if (ch >= KANA_FIRST && ch <= KANA_LAST) return jp.kana[ch - KANA_FIRST];
	/* (kanji and marks: the two of Lan's name stand among the katakana, the rest past them) */
	for (int c = 0x37; c < CODES; ++c)
		if (jp.letter[JP_BN6][c] == ch) return c;
	return -1;
}

static bool xrom_japanese(int xrom) { return xrom_loaded(xrom) && XR[xrom].layout && XR[xrom].layout->code[3] == 'J'; }

/* whether a cartridge beside BN6 names its chips and foes in kana */
static bool kana_beside(void) { return xrom_japanese(XROM_BN5_DS_US) || xrom_japanese(XROM_BN4_RED_SUN_US); }

/* ---- BN6's ---- */

/* the USA build's: its letters and marks to 0x44, then the Japanese build's in runs, each a step on */
static const struct { uint16_t first, last, step; } us_runs[] = {
	{ 0x45, 0x97, 0x3A }, { 0xA1, 0xA1, 0x1F }, { 0xA5, 0xA5, 0x1D }, { 0xA7, 0xA7, 0x1D }, { 0xAF, 0xB0, 0x1D }, { 0xB8, 0x106, 0x1A }, { 0x107, 0x1C8, 0 },
};

static const char us_signs[] = "-x=:%?+\020\020\020!&,\020.\020;'\"~/()\020\020>_";   /* (from 0x98) */

static int us_letter(int code) {
	if (code == 0) return ' ';
	if (code <= 0x0A) return '0' + code - 0x01;
	if (code <= 0x24) return 'A' + code - 0x0B;
	if (code == 0x25) return '*';
	if (code <= 0x3F) return 'a' + code - 0x26;
	if (code <= 0x44) return 1 + code - 0x40;
	/* (its own text has kana in entries it never shows: left out, but where another cartridge's names came in) */
	for (size_t i = 0; kana_beside() && i < sizeof us_runs / sizeof *us_runs; ++i)
		if (code >= us_runs[i].first && code <= us_runs[i].last) return jp_letter(JP_BN6, code - us_runs[i].step);
	return code >= 0x98 && code < 0x98 + (int)sizeof us_signs - 1 ? us_signs[code - 0x98] : NONE;
}

static int us_code(int ch) {
	if (ch == ' ') return 0;
	if (ch >= '0' && ch <= '9') return 0x01 + ch - '0';
	if (ch >= 'A' && ch <= 'Z') return 0x0B + ch - 'A';
	if (ch >= 'a' && ch <= 'z') return 0x26 + ch - 'a';
	if (ch == '*') return 0x25;
	if (ch < 128) {
		const char *at = ch == NONE ? NULL : strchr(us_signs, ch);
		return at ? 0x98 + (int)(at - us_signs) : -1;
	}
	int code = ch == 0x3001 ? 0x87 : jp_code(ch);
	if (code == 0x87) return 0xA4;   /* (the Japanese comma) */
	/* (its [L] [B] [R] [A] stand where the Japanese build has four of its letters: the small ones for three) */
	if (code >= 0x9B && code <= 0x9D) return 0x1A + jp_code(ch - 1);
	for (size_t i = 0; code >= 0 && i < sizeof us_runs / sizeof *us_runs; ++i)
		if (code + us_runs[i].step >= us_runs[i].first && code + us_runs[i].step <= us_runs[i].last) return code + us_runs[i].step;
	return -1;
}

/* the Virus Pet mark's cell: one no name has. The USA build's is its first
 * kana's, another empty one's where another cartridge's names are in kana. */
static int vp_code(void) {
	if (rom_bn6_japanese()) return 0x97;
	return kana_beside() ? 0xA0 : BN6_MARK_VP;
}

int rom_glyph(int ch) {
	if (ch == TEXT_MARK_VP) return vp_code();
	if (rom_bn6_japanese()) return jp_code(ch);
	return ch >= 1 && ch <= 5 ? BN6_MARK_RV + ch - 1 : us_code(ch);
}

/* the battle and the menu font's cells, and one of the battle font's kanji's that is the empty box, as most of them are */
#define CHIP_LETTERS 0x1C0
#define CHIP_EMPTY 0x10F

/* The bytes of one code at `out` (two of them), how many */
static int code_put(int code, uint8_t *out) {
	if (code < 0xE4) { out[0] = (uint8_t)code; return 1; }
	out[0] = 0xE4;
	out[1] = (uint8_t)(code - 0xE4);
	return 2;
}

int rom_codes(const char *s, uint8_t *out, int max) {
	int n = 0;
	for (int ch; (ch = text_next(&s)) != 0;) {
		int code = rom_glyph(ch);
		uint8_t b[2] = { 0xE9 };
		int k = ch == '\n' ? 1 : code_put(code < 0 ? 0 : code, b);
		if (n + k > max) break;
		memcpy(out + n, b, (size_t)k);
		n += k;
	}
	return n;
}

const uint8_t *rom_chip_letter(int ch) {
	int code = R.data ? rom_glyph(ch) : -1;
	if (code < 0 || code >= CHIP_LETTERS) return NULL;
	const uint8_t *font = R.data + rom_off(BN6_CHIP_FONT), *g = font + (uint32_t)code * BN6_CHIP_GLYPH;
	return code > CHIP_EMPTY && !memcmp(g, font + CHIP_EMPTY * BN6_CHIP_GLYPH, BN6_CHIP_GLYPH) ? NULL : g;
}

const uint8_t *rom_menu_letter(int ch) {
	int code = R.data ? rom_glyph(ch) : -1;
	return code < 0 || code >= CHIP_LETTERS ? NULL : R.data + rom_off(BN6_MENU_FONT) + (uint32_t)code * BN6_CHIP_GLYPH;
}

const uint8_t *rom_chat_letter(int ch, int *width) {
	int code = R.data ? rom_glyph(ch) : -1;
	*width = 0;
	if (code < 0) return NULL;
	int w = R.data[rom_off(BN6_CHAT_FONT_WIDTHS) + (uint32_t)code];
	*width = w > 16 ? 16 : w;
	return R.data + rom_off(BN6_CHAT_FONT) + (uint32_t)code * BN6_CHAT_GLYPH;
}

/* ---- A Japanese BN6's letters for the engine's English ---- */

/* the small letters in the battle font's strokes, drawn here: the column and the row of its cell a letter starts on, its rows */
static const struct { char ch; uint8_t left, top; const char *rows; } small_letters[] = {
	{ 'a', 1, 7, ".####. ....## .##### ##..## ##..## ##..## .#####" },
	{ 'b', 1, 4, "##.... ##.... ##.... #####. ##..## ##..## ##..## ##..## ##..## #####." },
	{ 'c', 1, 7, ".####. ##..## ##.... ##.... ##.... ##..## .####." },
	{ 'd', 1, 4, "....## ....## ....## .##### ##..## ##..## ##..## ##..## ##..## .#####" },
	{ 'e', 1, 7, ".####. ##..## ##..## ###### ##.... ##..## .####." },
	{ 'f', 2, 4, "..### .##.. .##.. ##### .##.. .##.. .##.. .##.. .##.. .##.." },
	{ 'g', 1, 7, ".##### ##..## ##..## ##..## ##..## .##### ....## .####." },
	{ 'h', 1, 4, "##.... ##.... ##.... #####. ##..## ##..## ##..## ##..## ##..## ##..##" },
	{ 'i', 3, 4, "## ## .. ## ## ## ## ## ## ##" },
	{ 'j', 1, 4, "..## ..## .... ..## ..## ..## ..## ..## ..## ..## ###." },
	{ 'k', 1, 4, "##.... ##.... ##.... ##..## ##.##. ####.. ###... ####.. ##.##. ##..##" },
	{ 'l', 3, 4, "##. ##. ##. ##. ##. ##. ##. ##. ##. .##" },
	{ 'm', 0, 7, "######. ##.#.## ##.#.## ##.#.## ##.#.## ##.#.## ##.#.##" },
	{ 'n', 1, 7, "#####. ##..## ##..## ##..## ##..## ##..## ##..##" },
	{ 'o', 1, 7, ".####. ##..## ##..## ##..## ##..## ##..## .####." },
	{ 'p', 1, 7, "#####. ##..## ##..## ##..## ##..## #####. ##.... ##...." },
	{ 'q', 1, 7, ".##### ##..## ##..## ##..## ##..## .##### ....## ....##" },
	{ 'r', 2, 7, "##.## ####. ##... ##... ##... ##... ##..." },
	{ 's', 1, 7, ".##### ##.... ##.... .####. ....## ....## #####." },
	{ 't', 2, 5, ".##.. .##.. ##### .##.. .##.. .##.. .##.. .##.. ..###" },
	{ 'u', 1, 7, "##..## ##..## ##..## ##..## ##..## ##..## .#####" },
	{ 'v', 1, 7, "##..## ##..## ##..## ##..## .####. .####. ..##.." },
	{ 'w', 0, 7, "##.#.## ##.#.## ##.#.## ##.#.## ##.#.## .#####. .##.##." },
	{ 'x', 1, 7, "##..## ##..## .####. ..##.. .####. ##..## ##..##" },
	{ 'y', 1, 7, "##..## ##..## ##..## ##..## ##..## .##### ....## .####." },
	{ 'z', 1, 7, "###### ....## ...##. ..##.. .##... ##.... ######" },
	{ ',', 1, 11, "## ## .# #." },
	{ '>', 1, 5, "##... .##.. ..##. ...## ..##. .##.. ##..." },
};

static int nibble(const uint8_t *row, int x) { return x & 1 ? row[x / 2] >> 4 : row[x / 2] & 15; }

static void nibble_set(uint8_t *row, int x, int v) {
	row[x / 2] = (uint8_t)(x & 1 ? (row[x / 2] & 0x0F) | v << 4 : (row[x / 2] & 0xF0) | v);
}

/* the picture `rows` into a cell of `pitch` bytes a row, `h` rows, from (x0, y0) on */
static void letter_draw(uint8_t *cell, int pitch, int h, int x0, int y0, const char *rows) {
	memset(cell, 0, (size_t)(pitch * h));
	int x = x0, y = y0;
	for (const char *p = rows; *p; ++p, ++x) {
		if (*p == ' ') { x = x0 - 1; ++y; }
		else if (*p == '#') nibble_set(cell + y * pitch, x, 1);
	}
}

/* the battle font's shade: right of the strokes, under them and across */
static void letter_shade(uint8_t *cell) {
	for (int y = 0; y < 16; ++y)
		for (int x = 0; x < 8; ++x) {
			const uint8_t *row = cell + y * 4;
			bool under = (x && nibble(row, x - 1) == 1) || (y && (nibble(row - 4, x) == 1 || (x && nibble(row - 4, x - 1) == 1)));
			if (under && !nibble(row, x)) nibble_set(cell + y * 4, x, 2);
		}
}

/* a letter of the menu font's in the chat font's cell: a capital's rows, the fourth on. What starts a row above them
 * (the digits, the brackets) goes without its sixth row, the same as one beside it in each. */
static void chat_letter(uint8_t *cell, const uint8_t *menu) {
	bool tall = false;
	for (int x = 0; x < 8; ++x) tall |= nibble(menu + 2 * 4, x) == 1;
	memset(cell, 0, BN6_CHAT_GLYPH);
	for (int y = 0; y < 12; ++y)
		for (int x = 0; x < 8; ++x)
			if (nibble(menu + (y + 3 - (tall && y < 3)) * 4, x) == 1) nibble_set(cell + y * 8, x, 1);
}

/* ... from its cell's first column on, as wide as its strokes and a gap; a digit's cell eight, so columns stand */
static void letter_trim(uint8_t *cell, uint8_t *width, bool digit) {
	int first = 16, last = -1;
	for (int y = 0; y < 12; ++y)
		for (int x = 0; x < 16; ++x)
			if (nibble(cell + y * 8, x) == 1) {
				if (x < first) first = x;
				if (x > last) last = x;
			}
	if (last < 0) return;
	int ink = last - first + 1, thin = ink < 3 && !digit, by = digit ? 0 : first - thin;
	*width = (uint8_t)(digit ? 8 : ink + 1 + 2 * thin);
	for (int y = 0; y < 12; ++y) {
		uint8_t row[8];
		memcpy(row, cell + y * 8, sizeof row);
		for (int x = 0; x < 16; ++x) nibble_set(cell + y * 8, x, x + by >= 0 && x + by < 16 ? nibble(row, x + by) : 0);
	}
}

void rom_letters(uint8_t *bn6) {
	uint8_t *chat = bn6 + rom_off(BN6_CHAT_FONT), *chip = bn6 + rom_off(BN6_CHIP_FONT), *widths = bn6 + rom_off(BN6_CHAT_FONT_WIDTHS);
	const uint8_t *menu = bn6 + rom_off(BN6_MENU_FONT);
	for (size_t i = 0; i < sizeof small_letters / sizeof *small_letters; ++i) {
		char ch = small_letters[i].ch;
		uint8_t *cell = chip + (size_t)jp_code(ch) * BN6_CHIP_GLYPH;
		letter_draw(cell, 4, 16, small_letters[i].left, small_letters[i].top, small_letters[i].rows);
		letter_shade(cell);
	}
	/* (its version marks stand a row higher than the USA build's, which chips_vp_mark takes the Virus Pet's from) */
	for (int ch = 1; ch <= 5; ++ch) {
		uint8_t *cell = chat + (size_t)jp_code(ch) * BN6_CHAT_GLYPH;
		memmove(cell + 8, cell, BN6_CHAT_GLYPH - 8);
		memset(cell, 0, 8);
		letter_trim(cell, widths + jp_code(ch), false);
	}
	for (int ch = '!'; ch <= '~'; ++ch) {
		int code = jp_code(ch);
		if (code <= 0) continue;
		uint8_t *cell = chat + (size_t)code * BN6_CHAT_GLYPH;
		/* (the marks it has none of, and its dot, a single pixel) */
		if (ch == ',') letter_draw(cell, 8, 12, 0, 8, ".## .## ..# .#.");
		else if (ch == '.') letter_draw(cell, 8, 12, 0, 9, "## ##");
		else if (ch == '>') letter_draw(cell, 8, 12, 0, 3, "#... .#.. ..#. ...# ..#. .#.. #...");
		else chat_letter(cell, menu + (size_t)code * BN6_CHIP_GLYPH);
		letter_trim(cell, widths + code, ch >= '0' && ch <= '9');
	}
	/* (the chat box draws a letter in as many rows as it is wide, and one more: its own are all 11 wide) */
	uint8_t *rows = bn6 + rom_off(BN6_CHAT_LETTER_ROWS);
	rows[0] = 11;
	rows[1] = 0x26;   /* (movs r6, as in the USA build) */
}

/* ---- The archives ---- */

/* the character at `s` as the running BN6 spells its text: the bytes it takes, itself in `*ch` */
static size_t letter_at(const uint8_t *s, size_t n, int *ch) {
	size_t k = rom_code_len(s, n);
	int code = k == 2 ? 0xE4 + s[1] : s[0];
	*ch = rom_bn6_japanese() ? jp_letter(JP_BN6, code) : us_letter(code);
	return k;
}

/* a character at the end of a string `*o` long: false where it does not fit */
static bool put(char *out, size_t outlen, size_t *o, int ch) {
	if (ch == NONE) return true;
	const char *pair = pair_of(ch);
	size_t k = text_put(out + *o, outlen - *o, pair ? pair[0] : ch);
	*o += k;
	return k && (!pair || put(out, outlen, o, pair[1]));
}

void rom_text_bytes(const uint8_t *s, size_t n, char *out, size_t outlen) {
	if (!outlen) return;
	size_t o = 0;
	out[0] = 0;
	for (size_t i = 0; i < n && s[i] < 0xE5;) {
		int ch;
		i += letter_at(s + i, n - i, &ch);
		if (!put(out, outlen, &o, ch)) break;
	}
}

/* Entry `index` of the text archive at offset `archive` of ROM `data`
 * (ROM_SIZE bytes): where its bytes begin, `*n` of them to the ROM's end
 * (64 at most) */
static const uint8_t *entry_of(const uint8_t *data, uint32_t archive, int index, size_t *n) {
	uint32_t at = archive + 2u * (uint32_t)index, p = ROM_SIZE;
	if (at + 2 <= ROM_SIZE) p = archive + (uint32_t)(data[at] | data[at + 1] << 8);
	*n = p < ROM_SIZE ? ROM_SIZE - p : 0;
	if (*n > 64) *n = 64;
	return data + (p < ROM_SIZE ? p : 0);
}

void rom_text(uint32_t archive, int index, char *out, size_t outlen) {
	size_t n;
	const uint8_t *s = entry_of(R.data, archive, index, &n);
	rom_text_bytes(s, n, out, outlen);
}

/* A code of BN5 Team Colonel's text as BN6's code of the same glyph
 * (docs/rom/bn5-world.md, BN5's text: both fonts compared glyph for glyph):
 * the same to 0x3F (space, digits, letters, *), then five on, as BN6 put
 * its version marks at 0x40-0x44 before the rest, three on past BN5's own
 * marks; its marks BN6 has none of (DS, V2, V3) as the pairs they spell,
 * and -1 for a glyph BN6's font lacks (its alpha, beta, omega and three
 * more) */
static int bn5_code(int c) {
	if (c < 0x40) return c;
	if (c <= 0x92 || (c >= 0x94 && c <= 0x9A)) return c + 5;
	if (c >= 0xA0 && c <= 0xAD && c != 0xA5) return c + 3;
	switch (c) {
	case 0x93: case 0x9C: return 0x98;   /* a dash (BN6's names spell theirs 0x98; its 0xA1 is the same glyph) */
	case 0x9D: return 0xA2;              /* ! */
	case 0x9E: case 0x107: return 0x43;  /* the SP mark, the chips' and the Navis' */
	case 0x9F: return PAIR_DS;
	case 0xAE: return PAIR_V2;
	case 0xAF: return PAIR_V3;
	case 0x9B: case 0xA5: case 0xB1: case 0xB4: return 0xA0;   /* the empty box */
	case 0xB0: case 0xB5: case 0xB6: case 0xB7: return -1;
	default: return c < 0xE4 ? c : -1;   /* (0xB2, 0xB3, 0xB8 on: the same) */
	}
}

/* ... and of BN4 Red Sun's: the same to 0x3F; its punctuation, 0x40 to
 * 0x57, BN6's 0x58 on (BN6 put its version marks and more before them:
 * BN4's dash 0x40 is BN6's 0x98, its plus 0x46 the 0x9E, its dot 0x4E the
 * 0xA6). Measured over its chips' names and the 64 descriptions it shares
 * word for word with BN6's or BN5's chip of the name: ten codes there
 * (0x40, 0x42, 0x43, 0x46, 0x4A, 0x4B, 0x4C, 0x4E, 0x51, 0x54), each 0x58
 * below BN6's every time; the rest of the run assumed (docs/multirom/
 * bn4-chips.md, The census). Past it, as they are */
static int bn4_code(int c) { return c >= 0x40 && c <= 0x57 ? c + 0x58 : c < 0xE4 ? c : -1; }

/* a code of `xrom`'s as the USA BN6's, a pair of letters, or -1 */
static int xrom_code(int xrom, int c) { return xrom == XROM_BN5_DS_US ? bn5_code(c) : xrom == XROM_BN4_RED_SUN_US ? bn4_code(c) : c; }

/* BN6's code of a character of another game's, or the two of a pair, into `dst`: its bytes */
static size_t letter_put(int ch, uint8_t *dst, size_t max) {
	const char *pair = pair_of(ch);
	if (pair) {
		size_t k = letter_put(pair[0], dst, max);
		return k ? k + letter_put(pair[1], dst + k, max - k) : 0;
	}
	int code = ch == NONE ? -1 : rom_glyph(ch);
	return code < 0 || max < (code < 0xE4 ? 1u : 2u) ? 0 : (size_t)code_put(code, dst);
}

size_t xrom_text_bn6(int xrom, const uint8_t *src, size_t n, uint8_t *dst, size_t max) {
	const bool kana = xrom_japanese(xrom);
	size_t k = 0;
	for (size_t i = 0; i < n && src[i] < 0xE5;) {
		size_t len = rom_code_len(src + i, n - i);
		int code = len == 2 ? 0xE4 + src[i + 1] : src[i];
		i += len;
		if (kana) { k += letter_put(jp_letter(xrom == XROM_BN5_DS_US ? JP_BN5 : JP_BN4, code), dst + k, max - k); continue; }
		code = xrom_code(xrom, code);
		if (code < 0) continue;
		if (pair_of(code) || rom_bn6_japanese()) k += letter_put(pair_of(code) ? code : us_letter(code), dst + k, max - k);
		else if (k < max) dst[k++] = (uint8_t)code;
	}
	return k;
}

void xrom_text(int xrom, uint32_t archive, int index, char *out, size_t outlen) {
	if (!xrom_loaded(xrom)) { if (outlen) out[0] = 0; return; }
	size_t n;
	if (xrom == XROM_BN5_DS_US && archive == BN5_CHIP_NAMES_HIGH) archive = BN5_DS_UPPER_NAMES;
	const uint8_t *s = entry_of(XR[xrom].data, archive, index, &n);
	uint8_t bn6[96];
	rom_text_bytes(bn6, xrom_text_bn6(xrom, s, n, bn6, sizeof bn6), out, outlen);
}

/* the arguments a script command of a description takes (a byte past it):
 * E8 three, F1 two, E7 one; E9 and E6 none; -1 one it does not know */
static int command_args(uint8_t c) {
	switch (c) {
	case 0xE8: return 3;
	case 0xF1: return 2;
	case 0xE7: return 1;
	case 0xE9: case 0xE6: return 0;
	default: return -1;
	}
}

size_t xrom_script_bn6(int xrom, const uint8_t *src, size_t n, uint8_t *dst, size_t max) {
	size_t k = 0;
	for (size_t i = 0; i < n && k < max;) {
		if (src[i] < 0xE5) {
			size_t run = i;
			while (run < n && src[run] < 0xE5) run += rom_code_len(src + run, n - run);
			k += xrom_text_bn6(xrom, src + i, run - i, dst + k, max - k);
			i = run;
			continue;
		}
		int args = command_args(src[i]);
		if (args < 0) { ++i; continue; }
		for (int j = 0; j <= args && i < n && k < max; ++j) dst[k++] = src[i++];
		if (dst[k - 1] == 0xE6 && !args) break;
	}
	return k;
}

void rom_desc_bytes(const uint8_t *s, size_t n, char *out, size_t outlen) { rom_desc_lines(s, n, out, outlen, ' '); }

void rom_desc_lines(const uint8_t *s, size_t n, char *out, size_t outlen, char line) {
	if (!outlen) return;
	size_t o = 0;
	out[0] = 0;
	for (size_t i = 0; i < n;) {
		uint8_t c = s[i];
		if (c == 0xE8) { i += 4; continue; }   /* ts_msg_open_quick_ext */
		if (c == 0xF1) { i += 3; continue; }   /* ts_text_speed */
		int ch = line;
		if (c == 0xE9) ++i;                    /* a new line */
		else if (c >= 0xE5) break;             /* ts_key_wait, ts_end */
		else i += letter_at(s + i, n - i, &ch);
		if (!put(out, outlen, &o, ch)) break;
	}
}
