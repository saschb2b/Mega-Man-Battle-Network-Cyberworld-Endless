/* The capsule's Security Cube on the PET. The ROM supplies both the
 * idle and the release, as it does for a P-Code out on the Net. */
#include "reward_pick_state.h"

#include <stdio.h>

#include "director_duel.h"
#include "director_state.h"
#include "meta.h"
#include "pet_look.h"
#include "save.h"

/* A packet runs in along each bus. The two outside traces end short of
 * the cube so its outline stays clear even on a small screen. */
static void traces(int x, int y, int side) {
	for (int dy = -1; dy <= 1; dy += 2) {
		fill_rect(x + (side < 0 ? -108 : 71), y + dy * 21, 37, 1, LOOK_SHADE);
		for (int i = 0; i < 10; ++i)
			fill_rect(x + side * (71 - i), y + dy * (21 - i), 1, 1, LOOK_SHADE);
		fill_rect(x + (side < 0 ? -61 : 39), y + dy * 11, 23, 1, LOOK_SHADE);
		fill_rect(x + side * 39 - 1, y + dy * 11 - 1, 3, 3, LOOK_SHADE);
	}
	fill_rect(x + (side < 0 ? -108 : 27), y, 81, 1, LOOK_SHADE);
	int d = 106 - (RP.locked ? RP.t % 60 * 2 : RP.t * 4);
	if (d >= 28) fill_rect(x + side * d - 2, y - 1, 5, 3, LOOK_EDGE);
}

static void lock_text(int x, int y) {
	char count[36] = "";
	const char *hint;
	bool local = duel_layer() && !layer_objs_duel_later;
	if (RP.kind == PICK_VAULT) {
		snprintf(count, sizeof count, "LIBRARY  %d / %d", D.objs.vault_count, meta_vault_need(run.depth));
		hint = "Collect more chip types.";
	} else if (local && duel_fought() && !profile.duel_beat) {
		hint = "Duel lost on this layer.";
	} else if (RP.kind == PICK_OFFICIAL && rival_clearance() < 2) {
		snprintf(count, sizeof count, "DUEL WINS  %d / 3", profile.duel_won);
		hint = profile.duel_won == 2 ? "Win the NetBattle." : "Win duels with ProtoMan.";
	} else {
		hint = local ? "Beat ProtoMan here." : "Win a duel with ProtoMan.";
	}
	SDL_Rect r = look_info(x + 2, y + 91, 226, 47, "LOCKED");
	if (*count) {
		int w = look_caps_width(count) + 10;
		look_tag(r.x + r.w - w - 3, y + 92, w, 7, count, LOOK_BAND);
	}
	fill_rect(r.x + 1, r.y + 1, r.w - 2, r.h - 1, LOOK_PAGE);
	look_text(r.x + 12, r.y + (r.h - LOOK_TEXT_H) / 2, hint, LOOK_INK, LOOK_INK_SHADE, TEXT_LEFT);
}

/* A scan across the PET reveals the Library choices during the usual
 * rest before A can take one. A sealed capsule never draws those rows. */
void vault_access(SDL_Rect room) {
	if (!RP.locked && RP.t >= VAULT_OPEN) return;
	int x = room.x, y = room.y;
	int h = RP.locked ? 86 : room.h - 4;
	int cx = x + room.w / 2, cy = y + 2 + h / 2;
	int scan = RP.locked ? 0 : SDL_max(0, RP.t - (VAULT_OPEN - 14)) * room.h / 14;
	SDL_Rect cover = { x, y + scan, room.w, room.h - scan };
	gfx_clip(&cover);
	fill_rect(x, y, room.w, room.h, LOOK_GREEN);
	look_window(x + 2, y + 2, room.w - 4, h, 0, false);
	traces(cx, cy, -1);
	traces(cx, cy, 1);
	/* Keep the X faces at their native 42 by 44. The two packets
	 * reach the cube together, and it clears before the scan. */
	int t = RP.locked ? 0 : RP.t - VAULT_RELEASE;
	if (t < 4) anim_portrait(&RP.cube, cx, cy, 44, 0, 255);
	if (t > 0 && t < 10) anim_portrait(&RP.cube, cx, cy, 44, SPRITE_WHITE, t < 4 ? t * 63 : (10 - t) * 42);
	if (scan) fill_rect(x, y + scan, room.w, 2, LOOK_EDGE_HI);
	if (RP.locked) lock_text(x, y);
	gfx_clip(NULL);
}
