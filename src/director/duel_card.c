/* The PET's challenge screen, the two clocks and Chaud's result.
 * The offer holds the field. The verdict shares the existing dialogue. */
#include "director_duel.h"

#include "audio.h"
#include "data.h"
#include "director.h"
#include "director_see.h"
#include "director_state.h"
#include "director_folder.h"
#include "duel_words.h"
#include "emu.h"
#include "text.h"
#include "pet_look.h"
#include "platform.h"
#include "pixfont.h"
#include "save.h"
#include "talk.h"

enum { LAND = 8, SEAL = 14 };
static const SDL_Color INK = { 4, 24, 49, 255 }, SOFT = { 181, 214, 231, 255 };

static struct {
	int hp, max;
	uint32_t was;
	bool take;
} panel;

bool director_duel_shown(void) { return D.duel_card == DUEL_CARD_OFFER; }

void director_duel_shut(void) {
	if (director_duel_shown()) platform_picture_taps(false);
	D.duel_card = D.duel_offer = 0;
}

/* Once the greeting ends, hold the field as ROUTE does. Only a fresh
 * press can take a duel. Leaving never sets the one-fight flag. */
void duel_card_frame(void) {
	if (director_duel_shown()) return;
	if (D.duel_card == DUEL_CARD_RESULT) {
		if (!talk_busy()) D.duel_card = DUEL_CARD_OFF;
		else if (director_cover() == COVER_CHAT && D.duel_age < 60 && ++D.duel_age == SEAL && profile.duel_beat)
			audio_sfx(SFX_CHIP_OK);
		return;
	}
	if (D.duel_offer && !talk_busy() && director_cover() == COVER_NONE && !(D.chosen & (1u << (D.duel_offer - 1)))) {
		D.duel_card = DUEL_CARD_OFFER;
		D.duel_age = 0;
		panel.take = false;
		panel.was = KEY_A | KEY_LEFT | KEY_RIGHT;
		director_megaman_hp(&panel.hp, &panel.max);
		platform_picture_taps(true);
		audio_sfx(SFX_SELECT);
	}
}

void director_duel_keys(uint32_t keys) {
	uint32_t now = keys & ~panel.was;
	panel.was = keys;
	if (D.duel_age < 60) ++D.duel_age;
	int x, y;
	if (platform_tap(&x, &y) && y >= P.core_y + 123 && y < P.core_y + 151 && x >= P.core_x + 16 && x < P.core_x + 224) {
		bool take = x < P.core_x + 120;
		now = take == panel.take ? KEY_A : KEY_LEFT;
	}
	if (now & KEY_B) panel.take = false;
	else if (now & (KEY_LEFT | KEY_RIGHT)) {
		panel.take = !panel.take;
		audio_sfx(SFX_CURSOR);
		return;
	} else if (!(now & KEY_A) || D.duel_age < 12) return;
	if (panel.take) {
		int i = D.duel_offer - 1;
		flag_set(D.objs.choice[i].flag);
		D.choices_due |= 1u << i;
	}
	D.duel_hush = keys;
	director_duel_shut();
	audio_sfx(panel.take ? SFX_CONFIRM : SFX_CANCEL);
}

/* A high gate can stay shut after a time trial, even a winning one.
 * Say what this particular race pays, before and after the fight. */
static const char *prize(bool result) {
	if (result && !profile.duel_beat) return "Gate closed";
	if (layer_objs_official_level == 1) return result ? "Chip Order open" : "Chip Order";
	bool opens = result ? D.duel_opened : layer_objs_duel_rung == 2 || rival_clearance() == 2;
	if (opens) return result ? "Vault open" : "MegaChip vault";
	if ((!result && !profile.duel_won) || (result && profile.duel_won == 1)) return "First clearance";
	return result ? "NetBattle next" : "A NetBattle next";
}

static const char *headline(void) {
	switch (profile.duel_last.result) {
	case DUEL_TIED: return "TIE";
	case DUEL_HIT: return "HIT";
	case DUEL_SLOW: return "SLOW";
	case DUEL_STOPPED: return "STOP";
	case DUEL_WITHDREW:
	case DUEL_RAN: return "RAN";
	default: return "WIN";
	}
}

void duel_card_describe(FILE *f) {
	const char *card = director_duel_shown() ? "offer" : D.duel_card == DUEL_CARD_RESULT ? "result" : "off";
	fprintf(f, "duelcard %s\nduelnext %s\n", card, duel_next(profile.duel_won));
	if (director_duel_shown()) fprintf(f, "choice %d/2\nduelanswer %s\n", panel.take ? 1 : 2, panel.take ? "take" : "later");
	if (D.duel_card) fprintf(f, "duelprize %s\n", prize(!director_duel_shown()));
	if (D.duel_card == DUEL_CARD_RESULT) fprintf(f, "duelmark %s\n", headline());
	fprintf(f, "duellast %u %u %u\n", (unsigned)profile.duel_last.result, profile.duel_last.mine, profile.duel_last.his);
}

static void label(int x, int y, const char *s, SDL_Color ink, int align) {
	pixfont_draw(x, y, s, ink, INK, align, 1);
}

/* Chaud speaks over the field. Only his verdict gets an inset. Keep
 * both times together, clear of the HP and of the two talkers. */
static void scorecard(void) {
	DuelFinish last = profile.duel_last;
	int slide = SDL_max(0, LAND - D.duel_age);
	int x = P.core_x + 51, y = P.core_y + 3 - slide * slide;
	gfx_clip(&(SDL_Rect){ P.core_x, P.core_y, CORE_W, CORE_H });
	look_box(x, y, 184, 44, LOOK_NAVY_LO);
	if (last.his) {
		char a[16], b[16];
		duel_clock(a, last.mine);
		duel_clock(b, last.his);
		label(x + 10, y + 8, "MegaMan", SOFT, PIXFONT_LEFT);
		label(x + 10, y + 18, "ProtoMan", SOFT, PIXFONT_LEFT);
		label(x + 108, y + 8, a, WHITE, PIXFONT_RIGHT);
		label(x + 108, y + 18, b, WHITE, PIXFONT_RIGHT);
	} else look_text(x + 10, y + 10, "NetBattle", LOOK_TEXT, INK, TEXT_LEFT);
	int w = 164;
	look_rule(x + 10, y + 28, w, LOOK_SHADE);
	if (D.duel_age >= SEAL) {
		pixfont_draw(x + 150, y + 10, headline(), WHITE, INK, PIXFONT_CENTER, 2);
		label(x + 92, y + 31, prize(true), LOOK_TEXT, PIXFONT_CENTER);
		if (profile.duel_beat && D.duel_age < SEAL + 12)
			fill_rect(x + 10 + (D.duel_age - SEAL) * 13, y + 28, 17, 1, WHITE);
	}
	gfx_clip(NULL);
}

/* Keep repeats together. A long formation falls back to its size. */
static void squad(char *out, size_t size) {
	const Encounter *e = &D.duel_enc;
	int ids[MAX_FOES], n = 0;
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *f = &e->foes[i];
		if (f->kind != FOE_ROCK) ids[n++] = f->id >= 0 ? f->id : enemy_id(f->kind == FOE_NAVI, f->family, f->version);
	}
	size_t k = 0;
	for (int i = 0; i < n && k < size; ++i) {
		if (ids[i] == -2) continue;
		char name[24] = "";
		if (ids[i] >= 0) enemy_name(ids[i], name, sizeof name);
		if (!name[0]) { k = 0; break; }
		int count = 1;
		for (int j = i + 1; j < n; ++j)
			if (ids[j] == ids[i]) { ids[j] = -2; ++count; }
		k += (size_t)snprintf(out + k, size - k, "%s%s", k ? ", " : "", name);
		if (count > 1 && k < size) k += (size_t)snprintf(out + k, size - k, " x%d", count);
	}
	if (!k || k >= size || look_text_width(out) > 144) snprintf(out, size, "%d viruses", n);
}

/* One invitation over the field. The biggest type belongs to the one
 * thing to beat. The PET triangle alone marks the answer. */
static void challenge_panel(void) {
	int x = P.core_x, y = P.core_y, mid = x + 120;
	int rung = layer_objs_duel_rung;
	bool battle = rung == 2;
	char hp[32], target[16], group[96], reward[64];
	snprintf(hp, sizeof hp, "HP %d/%d", panel.hp, panel.max);
	snprintf(reward, sizeof reward, "Win: %s", prize(false));
	fill_rect(x, y, CORE_W, CORE_H, rgba(4, 20, 40, 211));
	look_box(x + 16, y + 9, 208, 142, LOOK_NAVY_LO);
	look_title(x + 28, y + 20, battle ? "NetBattle" : "ProtoMan", LOOK_TEXT);
	label(x + 212, y + 20, hp, SOFT, PIXFONT_RIGHT);
	const char *goal = battle ? "ONE ON ONE" : rung ? "BEAT HIS TIME WITHOUT A HIT" : "BEAT HIS TIME";
	look_caps(mid - look_caps_width(goal) / 2, y + 38, goal, SOFT, INK);
	if (battle) {
		pixfont_draw(mid, y + 51, "ProtoMan", WHITE, INK, PIXFONT_CENTER, 3);
	} else {
		duel_clock(target, (uint32_t)layer_objs_duel_frames);
		pixfont_draw(mid, y + 51, target, WHITE, INK, PIXFONT_CENTER, 3);
		squad(group, sizeof group);
		look_text(mid, y + 77, group, LOOK_TEXT, INK, TEXT_CENTER);
	}
	look_text(mid, y + 94, reward, LOOK_TEXT, INK, TEXT_CENTER);
	label(mid, y + 111, duel_risk_words(rung), SOFT, PIXFONT_CENTER);
	look_rule(x + 28, y + 124, 184, LOOK_SHADE);
	look_text(x + 59, y + 129, battle ? "Battle" : "Race", LOOK_TEXT, INK, TEXT_LEFT);
	look_text(x + 151, y + 129, "Later", LOOK_TEXT, INK, TEXT_LEFT);
	look_choice(x + (panel.take ? 46 : 138), y + 129);
	look_fade_in(x, y, CORE_W, CORE_H, D.duel_age);
}

/* Both clocks use the same truncation as the verdict. The bar is time
 * remaining. The label changes too, so passing the target is unambiguous. */
void director_draw_duel(void) {
	if (!D.active) return;
	if (director_duel_shown()) { challenge_panel(); return; }
	if (D.duel_card == DUEL_CARD_RESULT && !D.town && director_cover() == COVER_CHAT) scorecard();
	if (!D.duel || layer_objs_duel_rung == 2 || !seen.battle || seen.on_map || seen.duel_still > 2 || !seen.timer) return;
	uint32_t t = seen.timer, target = (uint32_t)layer_objs_duel_frames;
	int x = P.core_x + 158, y = P.core_y + 18;
	bool clean = layer_objs_duel_rung == 1;
	char mine[16], his[16];
	duel_clock(mine, t);
	duel_clock(his, target);
	fill_rect(x, y, 80, clean ? 33 : 23, rgba(0, 16, 40, 204));
	label(x + 3, y + 2, t < target ? "YOU" : "LATE", WHITE, PIXFONT_LEFT);
	label(x + 76, y + 2, mine, WHITE, PIXFONT_RIGHT);
	label(x + 3, y + 12, "RIVAL", SOFT, PIXFONT_LEFT);
	label(x + 76, y + 12, his, WHITE, PIXFONT_RIGHT);
	if (clean) label(x + 40, y + 22, D.duel_hit ? "HIT" : "NO HITS", WHITE, PIXFONT_CENTER);
	if (t < target) fill_rect(x, y + (clean ? 31 : 21), (int)(80 * (target - t) / target), 2, SOFT);
}
