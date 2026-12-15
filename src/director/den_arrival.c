/* The bit BN6 just set on the BtlrCard gets one trip to the grass.
 * A field overlay only. It never holds the game or takes a key.
 * See docs/game/virus-partner.md, Joining the den. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_battler.h"
#include "bn6_expression.h"
#include "btlr_card.h"
#include "data.h"
#include "director.h"
#include "director_see.h"
#include "director_state.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"

enum { OPEN = 8, LIFT = 53, CROSS = 67, TOUCHDOWN = 81, CLOSE = 148, VIEW = 62 };

static void take_next(DenArrival *a) {
	a->count = card_families();
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		if (!(a->pending & (1u << ai))) continue;
		if (a->ai) { --a->count; continue; }
		a->pending &= ~(1u << ai);
		a->ai = ai;
		enemy_name(partner_id(ai, PET_V1), a->name, sizeof a->name);
		anim_play(&a->pet, sprite_get(SPR_VIRUS, ai), 0);
	}
}

/* Readable time on the field. A map, conversation, battle or an
 * earlier song find can all take the screen back. Fast forward can
 * run several emulated frames in one display frame. */
static bool clear_field(void) {
	return director_cover() == COVER_NONE && !seen.counts_a && !den.show_find &&
		!director_pick_shown() && !director_fork_shown() && !director_den_shown();
}

void den_arrival_frame(void) {
	DenArrival *a = &den.arrival;
	a->visible = false;
	if (!a->pending && !a->ai) return;
	if (!D.active || D.town) { *a = (DenArrival){ 0 }; return; }
	if (!clear_field()) return;
	a->visible = true;
	if (a->last == P.frame && a->ai) return;
	a->last = P.frame;
	if (!a->ai) take_next(a);
	if (++a->ticks > CLOSE) {
		a->visible = false;
		a->ai = a->ticks = 0;
		return;
	}
	anim_update(&a->pet);
	if (a->ticks == OPEN) audio_sfx(SFX_SELECT);
	if (a->ticks == LIFT) audio_sfx(SFX_WARP);
	if (a->ticks == TOUCHDOWN) audio_sfx(SFX_GOT);
}

void den_arrival_describe(FILE *f) {
	const DenArrival *a = &den.arrival;
	const char *step = !a->ai ? "none" : a->ticks < LIFT ? "card" : a->ticks < TOUCHDOWN ? "warp" : "den";
	fprintf(f, "recruit %s family %d visible %d tick %d\n", step, a->ai, a->visible, a->ticks);
}

/* The live V1 on the card, in a blue scanning grid. */
void den_scan(SDL_Rect r, int t) {
	fill_rect(r.x, r.y, r.w, r.h, LOOK_NAVY_LO);
	for (int i = 0; i < r.w; i += 9) fill_rect(r.x + i, r.y, 1, r.h, LOOK_NAVY);
	for (int j = 0; j < r.h; j += 9) fill_rect(r.x, r.y + j, r.w, 1, LOOK_NAVY);
	int y = r.y + (t * 2 % (r.h + 12)) - 6;
	fill_rect(r.x, y - 4, r.w, 5, rgba(89, 205, 255, 65));
	fill_rect(r.x, y, r.w, 1, LOOK_EDGE_HI);
	for (int i = 0; i < 4; ++i) {
		int x = r.x + (i & 1 ? r.w - 8 : 2), v = r.y + (i & 2 ? r.h - 3 : 2);
		fill_rect(x, v, 6, 1, LOOK_EDGE_HI);
		fill_rect(x + (i & 1 ? 5 : 0), v - (i & 2 ? 4 : 0), 1, 5, LOOK_EDGE_HI);
	}
}

static void transfer(SDL_Rect r, int t) {
	int d = abs(t - CROSS), x = r.x + r.w / 2;
	int width = d > 7 ? 14 - d : d;
	fill_rect(x - width - 4, r.y, width * 2 + 9, r.h, rgba(121, 253, 255, 90));
	fill_rect(x - width, r.y, width * 2 + 1, r.h, LOOK_PAGE);
	for (int i = -4; i <= 4; ++i) {
		int y = (i * i * 7 + 4 * (t - LIFT)) % (r.h + 10);
		fill_rect(x + i * 5, r.y + (t < CROSS ? r.h - y : y - 8), 2, 8, LOOK_EDGE_HI);
	}
}

static void portrait(const DenArrival *a, SDL_Rect r) {
	int t = a->ticks, cx = r.x + r.w / 2, cy = r.y + r.h / 2;
	if (t < CROSS) den_scan(r, t);
	else den_garden_view((SDL_Rect){ 112, 43, r.w, r.h }, r, false);
	int jump = t - TOUCHDOWN;
	int h = jump > 0 && jump < 16 ? jump * (16 - jump) / 14 : 0;
	int d = abs(t - CROSS);
	int size = t < CROSS ? 29 : 26;
	if (d < 8) size = d * size / 8;
	if (size) {
		int y = cy + (t >= CROSS ? 2 : 0) - h;
		anim_portrait(&a->pet, cx, y, size, virus_palette(a->ai, PET_V1), 255);
		if (d < 14) anim_portrait(&a->pet, cx, y, size, SPRITE_WHITE, (14 - d) * 18);
	}
	if (d < 14) transfer(r, t);
	if (jump >= 0) {
		Sprite *star = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
		if (jump / 2 < sprite_frame_count(star, 8))
			sprite_draw_frame(star, 8, jump / 2, cx - 17, cy + 6, false, 0, FX_HALF);
		sprite_draw_frame(sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL), 4, 0,
			cx + 18, cy - 4 - (jump < 28 ? jump / 4 : 7), false, 0, FX_HALF);
	}
}

void den_arrival_draw(void) {
	const DenArrival *a = &den.arrival;
	if (!a->visible || !clear_field()) return;
	bool grass = a->ticks >= CROSS;
	int w = look_text_width(a->name) + VIEW + 23;
	if (w < 175) w = 175;
	int x = P.core_x + 237 - w, y = P.core_y + 3;
	int t = a->ticks, edge = t <= OPEN ? t : t > CLOSE - OPEN ? CLOSE - t : OPEN;
	SDL_Rect show = { x, y, w, 44 * edge / OPEN };
	if (!show.h) return;
	gfx_clip(&show);
	SDL_Rect f = look_box(x, y, w, 44, LOOK_NAVY);
	int u = f.x + VIEW + 1, width = f.w - VIEW - 1;
	fill_rect(u, f.y, width, 13, grass ? LOOK_BAND : LOOK_NAVY_LO);
	look_title(u + 5, f.y + 3, grass ? "VIRUS DEN" : "BTLRCARD", LOOK_PAGE);
	char count[12];
	snprintf(count, sizeof count, "%d/%d", a->count, BN6_CARD_FAMILIES);
	const char *mark = grass ? "NEW!" : count;
	look_title(u + width - 5 - look_title_width(mark), f.y + 3, mark, LOOK_GOLD);
	look_text(u + width / 2, f.y + 18, a->name, LOOK_PAGE, LOOK_NAVY_LO, TEXT_CENTER);
	fill_rect(u - 1, f.y, 1, f.h, LOOK_EDGE);
	SDL_Rect r = { f.x, f.y, VIEW, f.h }, part;
	if (SDL_IntersectRect(&show, &r, &part)) {
		gfx_clip(&part);
		portrait(a, r);
	}
	gfx_clip(NULL);
}
