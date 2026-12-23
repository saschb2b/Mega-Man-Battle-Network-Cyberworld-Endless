/* What is in the Mystery Data the map marks, where Yai has told MegaMan
 * (docs/game/friend-duties/the-way-home.md). */
#include "director_map_art.h"

#include <stdio.h>

#include "bn6.h"
#include "chip_entry.h"
#include "data.h"
#include "director_see.h"
#include "director_state.h"
#include "net.h"
#include "pet_look.h"
#include "scripts.h"
#include "shop.h"

/* A Mystery Data's contents in a few capitals */
static void find_name(uint32_t find, char *out, size_t n) {
	int kind = (int)(find >> 16), what = (int)(find & 0xFFFFu);
	ChipInfo chip;
	*out = 0;
	if (kind == 1) {
		chip_info((int)((unsigned)what & CHIP_ID_MASK), &chip);
		snprintf(out, n, "%s", chip.name);
	}
	else if (kind == 3) snprintf(out, n, "%dZ", what);
	else if (kind == 5) snprintf(out, n, "%d BugFrag", what);
	else if (kind == MD_KIND_PROGRAM) program_name((what - BN6_PROGRAM_ITEMS) / 4, out, n);
	else if (what == SCRIPTS_HP_MEMORY) snprintf(out, n, "HPMemory");
	else if (what == SCRIPTS_SECRET_DATA) snprintf(out, n, "ScrtData");
	else if (what == SCRIPTS_COLOR_DATA) snprintf(out, n, "ColrData");
	else if (what == SUB_UNLOCKER) snprintf(out, n, "Unlocker");
	else if (what >= SCRIPTS_REG_UP1 && what <= SCRIPTS_REG_UP1 + 2) snprintf(out, n, "RegUP%d", what - SCRIPTS_REG_UP1 + 1);
	else snprintf(out, n, "?");
}

/* ... written under its mark, or over it, or left off where there is no
 * room between the others: Yai's hand (duty_glide.h) */
void map_finds(const MapView *m) {
	SDL_Rect had[16], at;
	int n = 0;
	for (int k = 0; seen.md_named && k < D.objs.nmd && n < 16; ++k) {
		if (!(seen.md_marked >> k & 1)) continue;
		int x = (int)layer.obj[D.objs.md_obj[k]].x, y = (int)layer.obj[D.objs.md_obj[k]].y, over = 0;
		int sx = map_x(m, x, y), sy = map_y_raw(m, x, y) - map_elev(m, D.seen[y][x] && layer.level[y][x]);
		char s[32];
		find_name(D.objs.md_find[k], s, sizeof s);
		int w = look_caps_width(s) + 4;
		if (!map_inside(m, sx, sy, 4)) continue;
		for (int up = 0; up < 2; ++up) {
			at = (SDL_Rect){ sx - w / 2, up ? sy - 13 : sy + 5, w, LOOK_CAPS_H + 4 };
			if (at.x < m->bx) at.x = m->bx;
			if (at.x + w > m->bx + m->bw) at.x = m->bx + m->bw - w;
			over = at.y < m->by || at.y + at.h > m->by + m->bh;
			for (int i = 0; i < n; ++i) over |= SDL_HasIntersection(&at, &had[i]);
			if (!over) break;
		}
		if (over) continue;
		had[n++] = at;
		map_art_pill(at.x, at.y, at.w, at.h, map_art_mystery(D.objs.md_colour[k]), rgba(10, 38, 62, 235));
		look_caps(at.x + 2, at.y + 2, s, LOOK_PAGE, rgba(0, 0, 0, 0));
	}
}
