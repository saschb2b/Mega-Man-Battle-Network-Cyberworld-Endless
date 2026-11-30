/* fork_read.h. A read's boxes as the NAVIGATOR box's pages: each box
 * wrapped as the PET's letters wrap (a word never cut, a line broken where
 * the next word would pass the page's edge), three lines a page. */
#include "fork_read.h"

#include <stdio.h>
#include <string.h>

#define BOX_LINES 16

/* box `b`'s lines (its speaker's mark left off): how many */
static int wrap_box(const char *b, size_t len, int w, ForkReadWidth width, char lines[BOX_LINES][FORK_READ_LINE]) {
	if (len >= 3 && b[0] == '@' && b[2] == ' ') { b += 3; len -= 3; }
	int n = 0;
	char cur[FORK_READ_LINE] = "";
	for (size_t i = 0; i < len && n < BOX_LINES;) {
		while (i < len && b[i] == ' ') ++i;
		if (i >= len) break;
		if (b[i] == '\n') {
			if (*cur) snprintf(lines[n++], FORK_READ_LINE, "%s", cur);
			*cur = 0;
			++i;
			continue;
		}
		size_t k = i;
		while (k < len && b[k] != ' ' && b[k] != '\n') ++k;
		char next[2 * FORK_READ_LINE];
		snprintf(next, sizeof next, "%s%s%.*s", cur, *cur ? " " : "", (int)(k - i), b + i);
		if (*cur && width(next) > w) {
			snprintf(lines[n++], FORK_READ_LINE, "%s", cur);
			snprintf(cur, sizeof cur, "%.*s", (int)(k - i), b + i);
		} else {
			/* (a word longer than a line is kept to the line's room, as a line is) */
			size_t m = strlen(next);
			if (m >= sizeof cur) m = sizeof cur - 1;
			memcpy(cur, next, m);
			cur[m] = 0;
		}
		i = k;
	}
	if (*cur && n < BOX_LINES) snprintf(lines[n++], FORK_READ_LINE, "%s", cur);
	return n;
}

/* a box of `lines`' pages: as few as three lines a page allow */
static int box_pages(int lines) { return (lines + FORK_READ_LINES - 1) / FORK_READ_LINES; }

/* walks the read's boxes; where `want` >= 0, page `want` into `out`: the pages counted */
static int walk(const char *read, int want, int w, ForkReadWidth width, ForkReadPage *out) {
	int count = 0;
	for (const char *b = read; b && *b;) {
		const char *end = strchr(b, '|');
		size_t len = end ? (size_t)(end - b) : strlen(b);
		char lines[BOX_LINES][FORK_READ_LINE];
		int n = wrap_box(b, len, w, width, lines), pages = box_pages(n);
		if (want >= count && want < count + pages) {
			/* (shared evenly, the first pages the fuller: four lines two and
			 * two, never three and a lone word) */
			int j = want - count, from = (j * n + pages - 1) / pages, to = ((j + 1) * n + pages - 1) / pages;
			out->n = 0;
			for (int i = from; i < to && out->n < FORK_READ_LINES; ++i) snprintf(out->line[out->n++], FORK_READ_LINE, "%s", lines[i]);
		}
		count += pages;
		b = end ? end + 1 : NULL;
	}
	return count;
}

int fork_read_page(const char *read, int k, int w, ForkReadWidth width, ForkReadPage *out) {
	out->n = 0;
	int count = walk(read, -1, w, width, out);
	if (count <= 0) return 0;
	k %= count;
	if (k < 0) k += count;
	walk(read, k, w, width, out);
	return count;
}
