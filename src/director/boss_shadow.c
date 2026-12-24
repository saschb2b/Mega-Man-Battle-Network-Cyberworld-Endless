/* The core's answer when MegaMan couldn't reach the copy.
 * The layer keeps the guardian it rolled, his crystal and the exit.
 * Only the visitor at the door, the battle and the departure change.
 * docs/game/bosses/sequence.md, The empty arena. */
#include "boss_stage.h"

#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "bn6_expression.h"
#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
#include "director_see.h"
#include "director_state.h"
#include "gamecall.h"
#include "gfx.h"
#include "guardians.h"
#include "pacing.h"
#include "platform.h"
#include "save.h"
#include "talk.h"
#include "xguardian.h"

static struct {
	int x, y, steps, phase, t, voices;
	NpcBody host;
	bool active, dark, face, borrowed;
} A;

void ambush_reset(void) { memset(&A, 0, sizeof A); }

int ambush_resume(int navi) {
	if (D.echo.defeated == GUARDIAN_DARKMEGA && D.echo.depth == run.depth && run.side_kind == LAYER_NORMAL) {
		D.act_guardian = guardian(GUARDIAN_DARKMEGA)->name;
		return GUARDIAN_DARKMEGA;
	}
	return navi;
}

static bool waiting(void) {
	int navi = D.objs.guardian.navi;
	return D.echo.rescue.stage == RESCUE_TAKEN && !caller_here() && run.depth >= profile_loss().depth + 2 &&
		run.mode == RUN_ENDLESS && run.side_kind == LAYER_NORMAL && !layer.dark &&
		run.biome != BIOME_NEST && navi && !super_grand(navi) && !guardian_legend(navi);
}

/* Leave the keys with the player past the door save. Enough of the walk
 * to believe the guardian is gone. Also catch a player already on the
 * mark after a CONTINUE, with no more steps for the pilot to take. */
bool ambush_wait(void) {
	if (!waiting()) return false;
	int x = bn6_player_x(), y = bn6_player_y();
	if (!A.steps) { A.x = x; A.y = y; }
	int dx = x - A.x, dy = y - A.y;
	if (++A.steps < 90 && dx * dx + dy * dy < 32 * 32) return true;
	A.active = true;
	A.dark = xguardian_fightable(GUARDIAN_DARKMEGA);
	if (!A.dark) A.host = guardian_body(D.objs.guardian.navi, D.objs.guardian.face);
	else D.act_guardian = guardian(GUARDIAN_DARKMEGA)->name;
	return false;
}

bool ambush_active(void) { return A.active; }
bool ambush_dark(void) { return A.active && A.dark; }
bool ambush_face(void) { return A.active && A.face; }
bool ambush_corrupt(void) { return A.active && (A.phase == ARENA_TITLE || D.echo.stranger); }

/* Use the scheduled guardian's actual version and clock even when the
 * battle belongs to DarkMegaMan. The reward stays the area's own. */
int ambush_hp(int scheduled) {
	if (!A.active) return scheduled;
	if (A.dark) {
		const GuardianStage *g = &D.objs.guardian;
		int hp = guardian_moved(g->navi) ? xguardian_hp_fought(g->navi, g->version, run.depth) : navi_hp_fought(g->navi, g->version, run.depth);
		scheduled = pacing_clock_hp(hp, run.clock);
	}
	int base = profile_loss().max > scheduled ? profile_loss().max : scheduled;
	int hp = base + (base + 3) / 4;
	return hp > PARTY_HP_MOST ? PARTY_HP_MOST : hp;
}

bool ambush_enter(int t, bool there) {
	const GuardianStage *g = &D.objs.guardian;
	if (t == 24) game_call(BN6_CHAT_RUN_SCRIPT, D.objs.archive, (uint32_t)g->hush);
	if (t == 52) {
		game_call(BN6_CHAT_RUN_SCRIPT, D.objs.archive, (uint32_t)g->rumble);
		cinema_shake(12, 2);
	}
	if (t == 80) audio_sfx(SFX_DESC_OPEN);
	if (t == 116) {
		game_call(BN6_CHAT_RUN_SCRIPT, D.objs.archive, (uint32_t)g->prelude);
		cinema_shake(10, 3);
		audio_sfx(SFX_MATERIALIZE);
	}
	if (t < AMBUSH_LAND || !there) return false;
	ambush_title(profile_loss().depth);
	return true;
}

bool ambush_speak(bool final) {
	return talk_start(ambush_words(final, A.dark ? NULL : guardian(D.objs.guardian.navi)->name), FACE_MEGAMAN);
}

void ambush_stage(int phase, int t) {
	if (!A.active) return;
	A.phase = phase;
	A.t = t;
	bool face = (phase == ARENA_TITLE || phase == ARENA_AFTER) && talk_voice();
	if (!A.face && face) ++A.voices;
	A.face = face;
	if (phase == ARENA_TITLE && !A.dark && A.voices == 3 && !A.borrowed) {
		A.borrowed = true;
		audio_sfx(SFX_ENCOUNTER);
	}
	if (phase == ARENA_FALL && t == 1) audio_sfx(SFX_RECOVER);
	if (phase == ARENA_DROP) {
		D.echo.rescue.stage = RESCUE_FREED;
		if (A.dark) D.echo.defeated = GUARDIAN_DARKMEGA;
		A.active = false;
	}
}

void ambush_describe(FILE *f) {
	if (!A.active && !waiting()) return;
	const char *phase = !A.active ? A.steps ? "empty" : "waiting" :
		A.phase == ARENA_SEAL ? "rift" : A.phase == ARENA_AFTER ? "clear" :
		A.phase == ARENA_FALL ? "release" : A.dark ? "dark" : "host";
	fprintf(f, "ambush %s\n", phase);
	if (A.active) fprintf(f, "ambushbody %s\n", A.dark ? "DarkMega" : guardian(D.objs.guardian.navi)->name);
}

/* Reuse the split from the two voices, this time all the way down
 * the arena. The figure starts beyond it and steps through it. */
static SDL_Point mark(void) {
	const GuardianStage *g = &D.objs.guardian;
	return cinema_point(g->x, g->y, g->z);
}

static int direction(void) {
	const GuardianStage *g = &D.objs.guardian;
	return g->stand_x + g->stand_y <= g->x + g->y ? 1 : -1;
}

void ambush_picture(void) {
	if (!A.active || !seen.on_map || A.phase != ARENA_SEAL || A.t < 52 || A.t >= AMBUSH_LAND) return;
	int d = direction(), x = mark().x - P.core_x + 13 * d;
	int k = A.t < 72 ? A.t - 52 : A.t > AMBUSH_LAND - 20 ? AMBUSH_LAND - A.t : 20;
	echo_rift(emu_picture_pixels(), x - 30 * d, x + 30 * d, A.t % 64, k * 256 / 20, false, CORE_H);
}

static void host(SDL_Point p) {
	Sprite *s = sprite_get(A.host.list, A.host.index);
	if (!s) return;
	int n = sprite_frame_count(s, A.host.anim);
	sprite_draw_frame(s, A.host.anim, n ? A.t / 6 % n : 0, p.x, p.y, A.host.mirror, 0, FX_NO_SHADOW);
}

/* The split ran downwards. Now light spreads over the floor and
 * the pieces lift clear of it. Keep the brightest floors behind them. */
static void parting_light(SDL_Point p) {
	int t = A.t, fade = AMBUSH_RELEASE - t;
	int shade = t < 12 ? t * 11 : fade < 22 ? fade * 6 : 132;
	fill_rect(P.core_x, P.core_y, CORE_W, CORE_H, rgba(6, 4, 43, shade));
	for (int k = 0; k < 2; ++k) {
		int r = t - 15 - k * 12;
		if (r < 1 || r > 46) continue;
		SDL_Rect edge[96];
		int n = 0;
		for (int i = -r / 2; i <= r / 2; ++i) {
			int w = r - 2 * (i < 0 ? -i : i);
			edge[n++] = (SDL_Rect){ p.x - w, p.y + i, 2, 1 };
			edge[n++] = (SDL_Rect){ p.x + w, p.y + i, 2, 1 };
		}
		fill_rects(edge, n, rgba(109, 255, 247, (47 - r) * 5));
	}
	for (int k = 0; k < 14; ++k) {
		int age = t - 14 - k * 2;
		if (age < 0 || age > 48) continue;
		int x = p.x + (k * 17 % 31 - 15) * (age + 14) / 30;
		int y = p.y - k * 7 % 23 - age;
		int size = age > 33 ? 1 : 3;
		fill_rect(x, y, size, size, rgba(129, 239, 255, (49 - age) * 5));
		if (age == 14 || age == 15) {
			fill_rect(x - 2, y + 1, 7, 1, rgba(255, 255, 255, 255));
			fill_rect(x + 1, y - 2, 1, 7, rgba(255, 255, 255, 255));
		}
	}
}

/* Data rises away from the core this time. The bands of the copied
 * image separate, then each becomes a single point of light. */
static void release(SDL_Point p, Sprite *s, int face, const SDL_Rect *clip) {
	parting_light(p);
	for (int i = 0; i < 8; ++i) {
		int age = A.t - 4 * i;
		int t = age > 0 ? age : 0;
		int x = p.x + (i % 2 ? t : -t) / 3, y = p.y - t * t / 72;
		SDL_Rect band = { p.x - 42, y - 32 + 4 * i, 84, 4 };
		if (!SDL_IntersectRect(&band, clip, &band)) continue;
		gfx_clip(&band);
		if (t < 23) {
			sprite_draw_frame(s, face, 0, x, y, false, t > 7 ? SPRITE_WHITE : 0, FX_NO_SHADOW);
		} else if (t < 60) {
			int w = 1 + (60 - t) / 6;
			fill_rect(x - w, band.y + 1, w * 2, 1, rgba(102, 255, 247, (60 - t) * 6));
			fill_rect(x, band.y, 1, 3, rgba(255, 255, 255, (60 - t) * 6));
		}
	}
}

static void cross_over(SDL_Point p, Sprite *s, int face) {
	int d = direction(), step = A.phase == ARENA_SEAL && A.t < 116 ? 116 - A.t : 0;
	p.x += step * d;
	int anim = face + (step ? 8 : 0);
	int n = sprite_frame_count(s, anim), frame = n ? A.t / 5 % n : 0;
	bool clear = A.phase == ARENA_AFTER;
	int old = gfx_obj_alpha;
	gfx_obj_alpha = clear ? 96 : 160;
	sprite_draw_frame(s, anim, frame, p.x + d * (step ? 6 : 1), p.y - 1, false, SPRITE_WHITE, FX_NO_SHADOW);
	gfx_obj_alpha = old;
	sprite_draw_frame(s, anim, frame, p.x, p.y, false, 0, clear ? 0 : FX_DARK);
	if (!clear) {
		int y = p.y - (A.t / 2 % 28);
		fill_rect(p.x - 6, y, 13, 1, rgba(225, 77, 255, 192));
	}
}

void ambush_draw(int chat_top, int bar) {
	if (!A.active || !seen.on_map || D.town || D.warping || D.map_shown) return;
	if (A.phase == ARENA_SEAL && A.t < 80) return;
	if (A.phase < ARENA_SEAL || A.phase > ARENA_FALL) return;
	Sprite *s = sprite_get(SPR_NPC, BN6_OW_MEGAMAN);
	if (!s) return;
	SDL_Point p = mark();
	int face = D.objs.guardian.face & 7;
	SDL_Rect clip = { P.core_x, P.core_y + bar, CORE_W, (seen.chat ? chat_top : CORE_H - bar) - bar };
	gfx_clip(&clip);
	if (A.phase == ARENA_FALL) release(p, s, face, &clip);
	else if (A.phase == ARENA_TITLE && A.borrowed) host(p);
	else cross_over(p, s, face);
	gfx_clip(NULL);
}
