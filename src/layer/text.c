/* Text archive builder: the engine's strings in the running BN6's codes
 * (rom_text.h). */
#include "text.h"

#include <stdbool.h>
#include <string.h>

#include "bn6_expression.h"
#include "chips.h"
#include "layer_objs.h"
#include "mapslot.h"
#include "rom_text.h"
#include "script_kit.h"
#include "xpeople.h"

/* The version marks chip names carry as bytes 1-6 (rom_text.h): the chat
 * box's font has kanji where the chip font has them, so they are spelt
 * out ("BlastMn" and [EX] showed as "BlastMn" and a blank). */
static const char *mark_letters(int ch) {
	static const char *const marks[] = { "RV", "BX", "EX", "SP", "FZ", "VP" };
	return ch >= 1 && ch <= CHIPS_VP_MARK ? marks[ch - 1] : NULL;
}

/* a character's codes, a mark's as its two letters': how many bytes, 0
 * where `max` are too few */
static int letter(int ch, uint8_t *out, int max) {
	char one[4];
	const char *m = mark_letters(ch);
	if (!m) text_put(one, sizeof one, ch);
	return rom_codes(m ? m : one, out, max);
}

int ta_encode(const char *s, uint8_t *out, int max) {
	int n = 0;
	for (int ch, k; (ch = text_next(&s)) != 0 && (k = letter(ch, out + n, max - n)) != 0;) n += k;
	return n;
}

void ta_begin(TextArchive *t) { t->len = 0; t->n = 0; t->full = false; }

int ta_script(TextArchive *t) {
	if (t->n >= TEXT_MAX_SCRIPTS) { t->full = true; return t->n - 1; }
	t->off[t->n] = (uint16_t)t->len;
	return t->n++;
}

void ta_bytes(TextArchive *t, const uint8_t *b, int n) {
	if (t->len + n > TEXT_MAX_BYTES) { t->full = true; return; }
	memcpy(t->buf + t->len, b, (size_t)n);
	t->len += n;
}

void ta_text(TextArchive *t, const char *s) {
	uint8_t b[4];
	for (int ch; (ch = text_next(&s)) != 0;) ta_bytes(t, b, letter(ch, b, sizeof b));
}

void ta_open(TextArchive *t) { static const uint8_t b[] = { 0xE8, 0x00 }; ta_bytes(t, b, 2); }
void ta_wait(TextArchive *t) { static const uint8_t b[] = { 0xE7, 0x00 }; ta_bytes(t, b, 2); }
void ta_clear(TextArchive *t) { static const uint8_t b[] = { 0xF2 }; ta_bytes(t, b, 1); }
void ta_end(TextArchive *t) { static const uint8_t b[] = { 0xE6 }; ta_bytes(t, b, 1); }
void ta_mugshot(TextArchive *t, int m) { uint8_t b[] = { 0xF5, 0x00, (uint8_t)m }; ta_bytes(t, b, 3); }

/* Word wrap to the chat box: its text fits 22 characters a line (8 pixels
 * each, beside the face's place, which the box keeps with or without a
 * face); 20 leaves the page's arrow its room. Three lines a page. A
 * Japanese cartridge's letters are wider, so the pixels count too. */
#define LINE_CHARS 20
#define LINE_WIDTH (8 * LINE_CHARS)

#define MAX_LINES 24

typedef struct { int n, width; } Span;

/* the letters of `s` to `end` and their pixels, a mark as the `spelt`
 * letters of its two */
static Span span(const char *s, const char *end, int spelt) {
	Span r = { 0, 0 };
	for (int ch; s < end && (ch = text_next(&s)) != 0;) {
		const char *m = mark_letters(ch);
		for (int k = 0; k < (m ? spelt : 1); ++k, ++r.n) {
			int w;
			rom_chat_letter(m ? m[k] : ch, &w);
			r.width += w;
		}
	}
	return r;
}

/* Whether a line ends a sentence (a good place to turn the page). */
static bool sentence_end(const char *line) {
	size_t n = strlen(line);
	return n && (line[n - 1] == '.' || line[n - 1] == '!' || line[n - 1] == '?');
}

/* the box's lines, and the bytes and the letters of the one under way */
typedef struct {
	char text[MAX_LINES][3 * LINE_CHARS + 1];   /* (a kana's three bytes) */
	int n;
	size_t bytes;
	Span line;
} Lines;

static void line_end(Lines *l) {
	if (!l->bytes || l->n >= MAX_LINES) return;
	l->text[l->n++][l->bytes] = 0;
	l->bytes = 0;
	l->line = (Span){ 0, 0 };
}

/* `from` to `end` on the line under way, as far as it goes (a mark takes
 * one letter of it, its second one of the two the arrow has) */
static void line_letters(Lines *l, const char *from, const char *end) {
	while (from < end && l->n < MAX_LINES && l->line.n < LINE_CHARS) {
		const char *next = from;
		text_next(&next);
		Span one = span(from, next, 1);
		memcpy(l->text[l->n] + l->bytes, from, (size_t)(next - from));
		l->bytes += (size_t)(next - from);
		l->line.n += one.n;
		l->line.width += one.width;
		from = next;
	}
}

/* a word on the line under way, on the next one where that has no room */
static void line_word(Lines *l, const char *w, const char *end) {
	static const char space[] = " ";
	Span word = span(w, end, 2), gap = span(space, space + 1, 1);
	if (!word.n) return;
	if (l->line.n + 1 + word.n > LINE_CHARS || l->line.width + gap.width + word.width > LINE_WIDTH) line_end(l);
	if (l->bytes) line_letters(l, space, space + 1);
	line_letters(l, w, end);
}

/* `s` word-wrapped into the open box. Pages hold three lines; a box that
 * does not fill its pages evenly spreads its lines over them (four lines
 * are two pages of two, never three and one), turning where a sentence
 * ends if it can. */
static void wrap(TextArchive *t, const char *s) {
	static Lines l;
	l.n = 0;
	l.bytes = 0;
	l.line = (Span){ 0, 0 };
	for (const char *p = s;; ++p) {
		while (*p == ' ') ++p;
		const char *w = p;
		while (*p && *p != ' ' && *p != '\n') ++p;
		line_word(&l, w, p);
		if (*p != ' ') line_end(&l);
		if (!*p) break;
	}
	/* the fewest pages, then the page breaks that cost least: a page of one
	 * line, a page turned mid-sentence */
	int nl = l.n, pages = (nl + 2) / 3;
	enum { BIG = 1 << 20 };
	static int cost[MAX_LINES + 1][MAX_LINES / 3 + 2], from[MAX_LINES + 1][MAX_LINES / 3 + 2];
	for (int i = 0; i <= nl; ++i)
		for (int k = 0; k <= pages; ++k) cost[i][k] = BIG;
	cost[0][0] = 0;
	for (int k = 1; k <= pages; ++k)
		for (int i = 1; i <= nl; ++i)
			for (int take = 1; take <= 3 && take <= i; ++take) {
				int prev = cost[i - take][k - 1];
				if (prev >= BIG) continue;
				int c = prev + (take == 1 && nl > 1 ? 3 : 0) + (i < nl && !sentence_end(l.text[i - 1]) ? 2 : 0);
				if (c < cost[i][k]) { cost[i][k] = c; from[i][k] = i - take; }
			}
	int ends[MAX_LINES / 3 + 2];
	for (int k = pages, i = nl; k > 0; i = from[i][k], --k) ends[k - 1] = i;
	for (int k = 0, i = 0; k < pages; ++k) {
		if (k) { ta_wait(t); ta_clear(t); }
		for (int first = i; i < ends[k]; ++i) {
			if (i > first) ta_text(t, "\n");
			ta_text(t, l.text[i]);
		}
	}
}

void ta_wrap(TextArchive *t, const char *s) { wrap(t, s); }

void ta_page(TextArchive *t, int face, const char *s, bool first) {
	static const uint8_t hide[] = { 0xF5, 0x01 };
	if (face >= 0) ta_mugshot(t, face);
	else ta_bytes(t, hide, sizeof hide);
	if (first) ta_open(t); else ta_clear(t);
	wrap(t, s);
	ta_wait(t);
}

int ta_speaker(const char **s, int face) {
	static const struct { char mark; int face; } marks[] = {
		{ 'L', FACE_LAN }, { 'M', FACE_MEGAMAN }, { 'D', FACE_DAD }, { 'P', FACE_PROG }, { 'B', FACE_BEAST },
		{ 'R', FACE_ROLL }, { 'G', FACE_GUTS }, { 'I', FACE_GLIDE }, { 'X', FACE_DEX },
		{ 'A', FACE_YAI }, { 'K', FACE_MICK }, { 'T', FACE_CLERK },
		{ 'C', FACE_CHAUD }, { 'Y', FACE_MAYL }, { 'H', FACE_HEEL }, { 'N', FACE_NONE }, { 'E', FACE_MEGAMAN }, { 'V', FACE_MEGAMAN },
		{ 'O', FACE_MOM }, { 'J', FACE_ELDER }, { 'W', FACE_WILY },
		{ '1', FACE_NAVI }, { '2', FACE_NAVI_ROSE }, { '3', FACE_NAVI_BROWN }, { '4', FACE_TECH }, { '5', FACE_TECH_GOLD }, { '6', FACE_HEEL_RED },
		{ 'S', FACE_CAMP_MAN }, { 'F', FACE_CAMP_WOMAN }, { 'Z', FACE_LAN },
	};
	const char *p = *s;
	if (p[0] != '@') return face;
	for (unsigned i = 0; i < sizeof marks / sizeof *marks; ++i)
		if (p[1] == marks[i].mark) {
			int who = marks[i].face;
			p += 2;
			if (*p && strchr(XPEOPLE_MOODS, *p)) who = xpeople_face(who, *p++);
			while (*p == ' ') ++p;
			*s = p;
			return who;
		}
	return face;
}

/* The flag a page of the other MegaMan's is up under, or of the voice that
 * has his words: whoever inks the face goes by it */
static int voice_flag(const char *box) {
	if (box[0] != '@') return 0;
	return box[1] == 'E' ? LAYER_ECHO_FACE_FLAG : box[1] == 'V' ? LAYER_VOICE_FACE_FLAG : 0;
}

/* The animation the face shown next keeps, over its own */
static void mugshot_anim(TextArchive *t, int n) { uint8_t b[] = { BN6_TEXT_MUGSHOT, 0x03, (uint8_t)n }; ta_bytes(t, b, 3); }

void ta_pages(TextArchive *t, const char *boxes, int face, bool *first) {
	char box[200];
	int k = 0;
	for (const char *p = boxes;; ++p) {
		if (*p && *p != '|') { if (k < (int)sizeof box - 1) box[k++] = *p; continue; }
		box[k] = 0;
		k = 0;
		const char *b = box;
		bool asleep = box[0] == '@' && box[1] == 'Z';
		int voice = voice_flag(box);
		int f = ta_speaker(&b, face);
		/* Keep the mark through wrapping and the wait, then drop it
		 * before the next speaker, even if they have the same face. */
		if (voice) ta_flag_set(t, voice);
		if (asleep) mugshot_anim(t, BN6_MUGSHOT_EYES_SHUT);
		ta_page(t, f, b, *first);
		if (asleep) mugshot_anim(t, BN6_MUGSHOT_STILL);
		if (voice) ta_flag_clear(t, voice);
		*first = false;
		if (!*p) break;
	}
}

int ta_talk(TextArchive *t, const char *boxes, int face) {
	int i = ta_script(t);
	bool first = true;
	ta_pages(t, boxes, face, &first);
	ta_end(t);
	return i;
}

int ta_say(TextArchive *t, int face, const char *s) { return ta_talk(t, s, face); }

int ta_rom_pages(const uint8_t *a, int n, int i, uint8_t *out, int max) {
	if (i < 0 || 2 * i + 2 > n) return 0;
	int p = a[2 * i] | a[2 * i + 1] << 8, len = 0;
	while (p + 1 < n && len + 2 <= max) {
		uint8_t c = a[p];
		if (c == 0xF7 && (a[p + 1] == 0x02 || a[p + 1] == 0x04)) p += a[p + 1] == 0x02 ? 5 : 4;   /* (ts_position_text, ts_position_arrow) */
		else if (c == 0xEE) return a[p + 1] == 0xFF && len ? len : 0;   /* (ts_wait_hold: its end) */
		else if (c == 0xE7) { out[len++] = c; out[len++] = a[p + 1]; p += 2; }   /* (ts_key_wait) */
		else if (c == 0xE4) { out[len++] = c; out[len++] = a[p + 1]; p += 2; }   /* (a character of two bytes) */
		else if (c < 0xE5 || c == 0xE9 || c == 0xF2) { out[len++] = c; ++p; }   /* (a character, a line's break, ts_clear_msg) */
		else return 0;
	}
	return 0;
}

int ta_build(const TextArchive *t, uint8_t *out) {
	int head = t->n * 2;
	for (int i = 0; i < t->n; ++i) {
		uint16_t o = (uint16_t)(t->off[i] + head);
		out[i * 2] = (uint8_t)o;
		out[i * 2 + 1] = (uint8_t)(o >> 8);
	}
	memcpy(out + head, t->buf, (size_t)t->len);
	return head + t->len;
}

uint32_t ta_hash(const TextArchive *t) {
	uint32_t h = 2166136261u;
	for (int i = 0; i < t->len; ++i) h = (h ^ t->buf[i]) * 16777619u;
	for (int i = 0; i < t->n; ++i) h = (h ^ t->off[i]) * 16777619u;
	return h;
}

uint32_t ta_commit(TextArchive *t) {
	static uint8_t out[TEXT_ARCHIVE_MAX];
	return mapslot_alloc(out, ta_build(t, out));
}
