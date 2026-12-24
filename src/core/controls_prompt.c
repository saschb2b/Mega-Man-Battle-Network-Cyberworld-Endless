/* The same binding as Controls, with a raised key next to its verb.
 * In a timing window the key lifts and its face lights up. */
#include "controls_prompt.h"

#include <string.h>
#include "controls.h"
#include "controls_glyph.h"
#include "minifont.h"
#include "pet_look.h"
#include "pixfont.h"

/* Long keyboard names keep both ends, including the keypad number.
 * The cap never exceeds 47 pixels on a 240-wide field. */
static const char *binding(uint32_t button, char short_name[11], int *glyph) {
	int style;
	const char *s = controls_binding(button, &style);
	*glyph = controls_glyph(style, s);
	size_t n = strlen(s);
	if (n <= 10) return s;
	memcpy(short_name, s, 5);
	short_name[5] = '.';
	memcpy(short_name + 6, s + n - 4, 5);
	return short_name;
}

static int key_width(const char *s) {
	if (!s[1]) return 15;
	return (strlen(s) > 5 ? minifont_width(s, 1) : look_caps_width(s)) + 8;
}

int control_key_width(uint32_t button) {
	char name[11];
	int glyph;
	const char *s = binding(button, name, &glyph);
	return glyph ? GLYPH_WIDTH : key_width(s);
}

void control_key(int x, int y, uint32_t button, bool lit) {
	char name[11];
	int glyph;
	const char *s = binding(button, name, &glyph);
	if (glyph) {
		controls_glyph_draw(x, y, glyph, s, false, lit);
		return;
	}
	int w = key_width(s);
	SDL_Color rim = lit ? LOOK_GOLD : LOOK_METAL_HI;
	SDL_Color face = lit ? LOOK_GOLD : LOOK_NAVY_LO;
	SDL_Color ink = lit ? LOOK_NAVY_LO : LOOK_PAGE;
	if (lit) --y;
	fill_rect(x + 2, y + 1, w - 4, 11, LOOK_NAVY_LO);
	fill_rect(x, y + 3, w, 7, LOOK_NAVY_LO);
	fill_rect(x + 2, y, w - 4, 11, rim);
	fill_rect(x + 1, y + 1, w - 2, 9, rim);
	fill_rect(x + 2, y + 2, w - 4, 7, face);
	fill_rect(x + 3, y + 1, w - 6, 9, face);
	if (strlen(s) > 5) minifont_draw(x + 4, y + 3, s, ink, 1);
	else if (!s[1] && s[0] >= 'A' && s[0] <= 'Z') look_title(x + (w - look_title_width(s)) / 2, y + 2, s, ink);
	else look_caps(x + (w - look_caps_width(s)) / 2, y + 3, s, ink, rgba(0, 0, 0, 0));
}

int control_toggle_span(int w, uint32_t key, const char *label) {
	int width = pixfont_width(label, 1) + 5 + control_key_width(key);
	return SDL_min(w - 52, SDL_max(width + 12, w / 2));
}

void control_toggle(int x, int y, int w, bool second, uint32_t key, const char *current, const char *label) {
	int kw = control_key_width(key), top = y - CONTROL_TAB_H - 3;
	int width = pixfont_width(label, 1) + 5 + kw;
	int span = control_toggle_span(w, key, label);
	int active = x + (second ? span : 0);
	int start = x + (second ? 0 : w - span) + (span - width) / 2;
	control_key(start, top, key, false);
	pixfont_draw(start + kw + 5, top + 3, label, LOOK_NAVY_LO, (SDL_Color){ 0 }, PIXFONT_LEFT, 1);
	w -= span;
	fill_rect(active + 1, top, w - 2, y - top, LOOK_NAVY);
	fill_rect(active, top + 1, w, y - top - 1, LOOK_NAVY);
	look_title(active + (w - look_title_width(current)) / 2, top + 3, current, LOOK_TEXT);
}

int control_hint_width(uint32_t button, const char *action) {
	return control_key_width(button) + 3 + look_caps_width(action);
}

void control_hint(int x, int y, uint32_t button, const char *action) {
	control_key(x, y, button, false);
	look_caps(x + control_key_width(button) + 3, y + 3, action, LOOK_GOLD, LOOK_PANEL_SHADE);
}

int control_tag_width(uint32_t button, const char *action) {
	char name[11];
	int glyph;
	const char *s = binding(button, name, &glyph);
	if (glyph) return GLYPH_SMALL + 7 + look_caps_width(action);
	return (strlen(s) > 5 ? minifont_width(s, 1) : look_caps_width(s)) + 15 + look_caps_width(action);
}

void control_tag(int right, int y, uint32_t button, const char *action) {
	char name[11];
	int w = control_tag_width(button, action), x = right - w;
	fill_rect(x + 1, y, w - 2, 7, LOOK_BAND);
	fill_rect(x, y + 1, w, 5, LOOK_BAND);
	int glyph;
	const char *s = binding(button, name, &glyph);
	if (glyph) {
		controls_glyph_draw(x + 1, y, glyph, s, true, false);
		look_caps(x + GLYPH_SMALL + 3, y + 1, action, LOOK_GOLD, LOOK_GREEN_LO);
	} else if (strlen(s) > 5) {
		minifont_draw(x + 4, y + 1, s, LOOK_PAGE, 1);
		look_caps(x + 5 + minifont_width(s, 1), y + 1, ":", LOOK_PAGE, LOOK_GREEN_LO);
		look_caps(right - look_caps_width(action) - 4, y + 1, action, LOOK_GOLD, LOOK_GREEN_LO);
	} else look_hint(x + 4, y + 1, s, action);
}

static void action_line(char *line, int x, int y) {
	while (*line) {
		if (!strncmp(line, "{<>}", 4)) {
			look_arrow(x, y + 3, false);
			look_arrow(x + 10, y + 3, true);
			line += 4;
			x += 22;
		} else if (!strncmp(line, "{A}", 3) || !strncmp(line, "{B}", 3)) {
			uint32_t button = line[1] == 'A' ? BTN_A : BTN_B;
			control_key(x, y, button, false);
			x += control_key_width(button) + 4;
			line += 3;
		} else if (!strncmp(line, "{}", 2)) line += 2;   /* (no button: a line whose spaces stand as typed) */
		char *next = *line ? strchr(line + 1, '{') : NULL;
		if (next) *next = 0;
		look_text(x, y, line, LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
		if (!next) return;
		x += look_text_width(line) + 9;
		*next = '{';
		line = next;
	}
}

int control_info(const char *text, int x, int y, int w, int lines) {
	if (!strchr(text, '{')) return look_wrapped(text, x, y, w, lines, LOOK_INK, LOOK_INK_SHADE);
	for (int i = 0; i < lines && *text; ++i) {
		char row[128];
		size_t n = strcspn(text, "|");
		size_t take = n < sizeof row ? n : sizeof row - 1;
		memcpy(row, text, take);
		row[take] = 0;
		action_line(row, x, y);
		y += LOOK_LINE;
		text += n;
		if (*text) ++text;
	}
	return y;
}
