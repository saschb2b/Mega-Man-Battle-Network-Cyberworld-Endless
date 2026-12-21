/* The PET's challenge screen, the two clocks and Chaud's result.
 * The offer holds the field. The verdict shares the existing dialogue. */
#include "director_duel.h"

#include "audio.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
#include "director.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "guardians.h"
#include "text.h"
#include "pet_look.h"
#include "platform.h"
#include "pixfont.h"
#include "save.h"
#include "talk.h"

enum { LAND = 8, SEAL = 14 };
static const SDL_Color INK = { 4, 24, 49, 255 }, SOFT = { 181, 214, 231, 255 };

static struct {
	uint32_t was;
	bool take;
} panel;

bool director_duel_shown(void) { return D.duel_card == DUEL_CARD_OFFER; }

void director_duel_shut(void) {
	if (director_duel_shown()) platform_picture_taps(false);
	if (D.duel_pan) camera_focus(0, 0, 0);
	D.duel_card = D.duel_offer = D.duel_pan = 0;
}

/* The approach never takes the controls. The actor and his step stay
 * on his own panel even across gaps. Only the greeting moves the camera,
 * easing to the midpoint and lifting both pairs of feet above the chat. */
static void meeting(void) {
	const LayerObjs *o = &D.objs;
	if (o->script_of[OBJ_DUEL] < 0 || layer_objs_duel_later) return;
	int x = o->rival_x, y = o->rival_y, dx = x - bn6_player_x(), dy = y - bn6_player_y();
	int across = dx + dy, down = (dy - dx) / 2 + bn6_player_z() - o->rival_z;
	bool near = across > -99 && across < 99 && down > -43 && down < 63;
	if (near && !D.warping && !cinema_busy() && !flag_get(LAYER_RIVAL_LEFT_FLAG) && !flag_get(LAYER_RIVAL_RIGHT_FLAG))
		flag_set(across > 0 ? LAYER_RIVAL_LEFT_FLAG : LAYER_RIVAL_RIGHT_FLAG);
	if (!D.duel_offer || !near || boss_cinematic() || !emu_read8(BN6_CHATBOX)) {
		if (D.duel_pan) camera_focus(0, 0, 0);
		D.duel_pan = 0;
		return;
	}
	enum { PAN = 18 };
	if (D.duel_pan < PAN) ++D.duel_pan;
	int t = D.duel_pan * 256 / PAN;
	int weight = t * t * (768 - 2 * t) / 65536;
	camera_focus(x - dx / 2 - 20, y - dy / 2 + 20, weight);
}

/* Once the greeting ends, hold the field as ROUTE does. Only a fresh
 * press can take a duel. Leaving never sets the one-fight flag. */
void duel_card_frame(void) {
	if (director_duel_shown()) return;
	meeting();
	if (D.duel_card == DUEL_CARD_RESULT) {
		if (!talk_busy()) D.duel_card = DUEL_CARD_OFF;
		else if (director_cover() == COVER_CHAT && D.duel_age < 60) {
			++D.duel_age;
			if (D.duel_age == SEAL && profile.duel_beat) audio_sfx(SFX_CHIP_OK);
		}
		return;
	}
	if (D.duel_offer && !talk_busy() && !emu_read8(BN6_CHATBOX) && director_cover() == COVER_NONE && !(D.chosen & (1u << (D.duel_offer - 1)))) {
		D.duel_card = DUEL_CARD_OFFER;
		D.duel_age = 0;
		panel.take = false;
		panel.was = KEY_A | KEY_LEFT | KEY_RIGHT;
		platform_picture_taps(true);
		audio_sfx(SFX_SELECT);
	}
}

void director_duel_keys(uint32_t keys) {
	uint32_t now = keys & ~panel.was;
	panel.was = keys;
	if (D.duel_age < 60) ++D.duel_age;
	int x, y;
	if (platform_tap(&x, &y) && y >= P.core_y + 105 && y < P.core_y + 133 && x >= P.core_x + 16 && x < P.core_x + 224) {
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
	if (result && !profile.duel_beat) return profile.duel_last.result == DUEL_STOPPED ? "Lan stopped the battle" : "Gate closed";
	if (layer_objs_official_level == 1) return result ? "Chip Order open" : "Unlock Chip Order";
	bool opens = result ? D.duel_opened : layer_objs_duel_rung == 2 || rival_clearance() == 2;
	if (opens) return result ? "Vault open" : "Open the MegaChip vault";
	if ((!result && !profile.duel_won) || (result && profile.duel_won == 1)) return result ? "First clearance" : "Earn first clearance";
	return result ? "NetBattle next" : "Earn a NetBattle";
}

const char *director_duel_mark(int result) {
	switch (result) {
	case DUEL_TIED: return "TIE";
	case DUEL_HIT: return "HIT";
	case DUEL_SLOW: return "SLOW";
	case DUEL_STOPPED: return "LOSS";
	case DUEL_DELETED: return "DELETED";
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
	if (D.duel_card == DUEL_CARD_RESULT) fprintf(f, "duelmark %s\n", director_duel_mark(profile.duel_last.result));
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
	} else look_text(x + 10, y + 10, last.result == DUEL_RAN ? "Virus battle" : "NetBattle", LOOK_TEXT, INK, TEXT_LEFT);
	int w = 164;
	look_rule(x + 10, y + 28, w, LOOK_SHADE);
	if (D.duel_age >= SEAL) {
		pixfont_draw(x + 150, y + 10, director_duel_mark(last.result), WHITE, (SDL_Color){ 0 }, PIXFONT_CENTER, 2);
		label(x + 92, y + 31, prize(true), LOOK_TEXT, PIXFONT_CENTER);
		if (profile.duel_beat && D.duel_age < SEAL + 12)
			fill_rect(x + 10 + (D.duel_age - SEAL) * 13, y + 28, 17, 1, WHITE);
	}
	gfx_clip(NULL);
}

/* One invitation over the field. The biggest type belongs to the one
 * thing to beat. The PET triangle alone marks the answer. */
static void challenge_panel(void) {
	int x = P.core_x, y = P.core_y, mid = x + 120;
	int rung = layer_objs_duel_rung;
	const char *goal = rung == 2 ? "NETBATTLE" : rung ? "NO-HIT RACE" : "BEAT MY TIME";
	char time[16];
	duel_clock(time, (uint32_t)layer_objs_duel_frames);
	fill_rect(x, y, CORE_W, CORE_H, rgba(4, 20, 40, 211));
	look_box(x + 14, y + 24, 212, 111, rgba(24, 35, 57, 255));
	/* His visor faces the target. Keep the red on his side of the
	 * panel, behind the same 40 x 48 portrait as the greeting. */
	Sprite *mug = sprite_get(SPR_MUGSHOT, guardian_face(11));
	for (int k = 0; k < 48; ++k) {
		int left = 160 + k / 3;
		fill_rect(x + left, y + 32 + k, 223 - left, 1, rgba(174, 28, 62, 255));
	}
	if (mug) sprite_draw_frame(mug, 0, 0, x + 199, y + 56, false, 0, 0);
	look_title(x + 92 - look_title_width(goal) / 2, y + 36, goal, SOFT);
	pixfont_draw(x + 92, y + 53, rung == 2 ? "ProtoMan" : time, WHITE, (SDL_Color){ 0 }, PIXFONT_CENTER, 3);
	look_text(mid, y + 85, prize(false), LOOK_TEXT, INK, TEXT_CENTER);
	look_rule(x + 27, y + 104, 186, LOOK_SHADE);
	look_text(x + 57, y + 111, rung == 2 ? "Battle" : "Race", LOOK_TEXT, INK, TEXT_LEFT);
	look_text(x + 150, y + 111, "Later", LOOK_TEXT, INK, TEXT_LEFT);
	look_choice(x + (panel.take ? 44 : 137), y + 111);
	look_fade_in(x, y, CORE_W, CORE_H, D.duel_age);
}

DuelDisplay director_duel_display(void) {
	if (!D.active || !D.duel) return (DuelDisplay){0};
	if (layer_objs_duel_rung == 2) return (DuelDisplay){ .active = true };
	return (DuelDisplay){
		.active = true, .no_hit = layer_objs_duel_rung == 1, .hit = D.duel_hit,
		.target = (uint32_t)layer_objs_duel_frames,
		.elapsed = seen.battle && !seen.on_map && seen.duel_still <= 2 ? seen.timer : 0,
	};
}

/* Both clocks use the same truncation as the verdict. The bar is time
 * remaining. The label changes too, so passing the target is unambiguous. */
void director_draw_race(int x, int y, DuelDisplay race) {
	uint32_t t = race.elapsed, target = race.target;
	if (!t || !target) return;
	int h = race.no_hit ? DUEL_H : DUEL_H - 10;
	char mine[16], his[16];
	duel_clock(mine, t);
	duel_clock(his, target);
	fill_rect(x, y, DUEL_W, h, rgba(0, 16, 40, 204));
	label(x + 3, y + 2, t < target ? "YOU" : "LATE", WHITE, PIXFONT_LEFT);
	label(x + 76, y + 2, mine, WHITE, PIXFONT_RIGHT);
	label(x + 3, y + 12, "RIVAL", SOFT, PIXFONT_LEFT);
	label(x + 76, y + 12, his, WHITE, PIXFONT_RIGHT);
	if (race.no_hit) label(x + 40, y + 22, race.hit ? "HIT" : "NO HITS", WHITE, PIXFONT_CENTER);
	if (t < target) fill_rect(x, y + h - 2, (int)(DUEL_W * (target - t) / target), 2, SOFT);
}

void director_draw_duel(void) {
	if (!D.active) return;
	if (director_duel_shown()) { challenge_panel(); return; }
	if (D.duel_card == DUEL_CARD_RESULT && !D.town && director_cover() == COVER_CHAT) scorecard();
	director_draw_race(P.core_x + DUEL_X, P.core_y + DUEL_Y, director_duel_display());
}
