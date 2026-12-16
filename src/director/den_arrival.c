/* A new family heads to the grass. An injured partner recovers at home.
 * Both play over the field without holding the game or taking a key.
 * See docs/game/virus-partner.md, Joining the den and Returning home. */
#include "den.h"

#include <stdlib.h>
#include "audio.h"
#include "bn6_battler.h"
#include "bn6_expression.h"
#include "btlr_card.h"
#include "data.h"
#include "den_habitat.h"
#include "director.h"
#include "director_home.h"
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

/* The chip recovered on the warp. Wait for the greeting to finish
 * so its voice and the warp do not compete with the recovery sound. */
enum { REST_BEAT = 10, REFILL = 24, REST_END = 72 };

static void recovery_frame(void) {
	DenRecovery *r = &den.recovery;
	if (!r->hp.ai) return;
	if (!D.active || !D.town || (D.town_seen && !home_in_hp())) {
		*r = (DenRecovery){ 0 };
		return;
	}
	if (!D.home_saved || (!r->ticks && !clear_field())) return;
	if (!r->ticks) {
		anim_play(&r->pet, sprite_get(SPR_VIRUS, r->hp.ai), 0);
		r->palette = virus_palette(r->hp.ai, partner_form_now(r->hp.ai));
	} else if (r->last == P.frame) return;
	r->last = P.frame;
	if (++r->ticks > REST_END) { *r = (DenRecovery){ 0 }; return; }
	anim_update(&r->pet);
}

void den_arrival_frame(void) {
	recovery_frame();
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
	fprintf(f, "healing %d tick %d\n", den.recovery.hp.ai, den.recovery.ticks);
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

static void recovery_bar(const PartnerRecovery *hp, int x, int y, int beat, int alpha) {
	int start = 18 * hp->before / hp->full;
	int tick = beat < 0 ? 0 : beat > REFILL ? REFILL : beat;
	int filled = start + (18 - start) * tick / REFILL;
	SDL_Color back = LOOK_NAVY_LO, fill = LOOK_GREEN_HI;
	back.a = fill.a = (Uint8)alpha;
	fill_rect(x - 10, y, 20, 4, back);
	if (filled) fill_rect(x - 9, y + 1, filled, 2, fill);
}

/* A resident and the same heart that lands in the garden. Keep the
 * number in MegaMan's HP box separate from his partner's recovery. */
static void recovery_draw(void) {
	const DenRecovery *r = &den.recovery;
	if (!r->ticks || !clear_field()) return;
	int t = r->ticks, beat = t - REST_BEAT;
	int x = P.core_x + 59, y = P.core_y + 13;
	int edge = t < REST_BEAT ? t : t > REST_END - REST_BEAT ? REST_END - t : REST_BEAT;
	int hop = beat > 0 && beat < 20 ? beat * (20 - beat) / 32 : 0;
	int alpha = edge * 255 / REST_BEAT;
	recovery_bar(&r->hp, x, y + 10, beat, alpha);
	anim_portrait(&r->pet, x, y - hop, 19, r->palette, alpha);
	if (beat < 0 || !edge) return;
	int lift = beat < 30 ? beat / 4 : 7;
	int old = gfx_obj_alpha;
	gfx_obj_alpha = alpha;
	sprite_draw_frame(sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL), 4, 0,
		x + 17, y + 2 - lift, false, 0, FX_HALF);
	int flash = beat - REFILL;
	Sprite *star = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	if (flash >= 0 && flash / 2 < sprite_frame_count(star, 8))
		sprite_draw_frame(star, 8, flash / 2, x + 9, y + 10, false, 0, FX_HALF);
	gfx_obj_alpha = old;
}

void den_arrival_draw(void) {
	recovery_draw();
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
	look_text(u + width / 2, f.y + (grass ? 14 : 18), a->name, LOOK_PAGE, LOOK_NAVY_LO, TEXT_CENTER);
	if (grass) {
		const char *place = den_land_name(den_native(a->ai));
		look_caps(u + (width - look_caps_width(place)) / 2, f.y + 29, place, LOOK_GOLD, LOOK_NAVY_LO);
	}
	fill_rect(u - 1, f.y, 1, f.h, LOOK_EDGE);
	SDL_Rect r = { f.x, f.y, VIEW, f.h }, part;
	if (SDL_IntersectRect(&show, &r, &part)) {
		gfx_clip(&part);
		portrait(a, r);
	}
	gfx_clip(NULL);
}
