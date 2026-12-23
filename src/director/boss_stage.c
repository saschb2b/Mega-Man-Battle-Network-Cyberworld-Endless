/* The guardian's entrance, defeat and exit. BN6 draws and opens
 * the cyberbarrier on the map. We follow the actors and the way past them
 * with its camera. See docs/game/bosses/sequence.md. */
#include "boss_stage.h"

#include <stdlib.h>

#include "blockers.h"
#include "bn4.h"
#include "bn6_fields.h"
#include "boss.h"
#include "boss_actor.h"
#include "boss_rounds.h"
#include "cinema.h"
#include "director_see.h"
#include "director_state.h"
#include "encounter.h"
#include "flags.h"
#include "gamecall.h"
#include "gfx.h"
#include "guardians.h"
#include "lean.h"
#include "platform.h"
#include "rom.h"
#include "xbackdrop.h"
#include "xsong.h"

enum { SEAL_HUSH = 24, SEAL_LOCK = 36, SEAL_LOGIN = 66, SEAL_LAND = 78, SEAL_TITLE = 96 };

void boss_stage_bn4_fight(Encounter *e, int tournament) {
	static const int venues[] = { BN4_BG_DEN, BN4_BG_EAGLE, BN4_BG_RED_SUN };
	if (tournament >= BN4_TOURNAMENT_FREE) {
		emu_battle_force(e);
		return;
	}
	int bg = xbackdrop_bn4(tournament < 0 ? BN4_BG_DUO : venues[tournament]);
	int song = tournament < 0 ? BN4_SONG_DUO : BN4_SONG_TOURNAMENT;
	e->song = xsong_install_sound(XROM_BN4_RED_SUN_US, song, e->song);
	emu_battle_force_venue(e, bg);
}

/* The music falls away as MegaMan walks. The barrier comes into view.
 * The beam has its own sound, the prelude lands on his pose. */
bool boss_stage_enter(int t, bool there) {
	if (ambush_active()) return ambush_enter(t, there);
	const GuardianStage *g = &D.objs.guardian;
	if (t == SEAL_HUSH) game_call(BN6_CHAT_RUN_SCRIPT, D.objs.archive, (uint32_t)g->hush);
	if (t == SEAL_LOCK) {
		game_call(BN6_CHAT_RUN_SCRIPT, D.objs.archive, (uint32_t)g->rumble);
		cinema_shake(9, 2);
	}
	if (t == SEAL_LOGIN) {
		/* Keep the beam, but leave the single map actor out when the
		 * complete battle body is ready (npc_guardian). */
		if (g->navi == GUARDIAN_GROUNDMAN && boss_actor_ready()) flag_set(LAYER_SUPER_POSE_FLAG);
		flag_set(LAYER_BOSS_APPEAR_FLAG);
	}
	if (t == SEAL_LAND) {
		/* (whoever came up has no music of their own) */
		if (!caller_here()) game_call(BN6_CHAT_RUN_SCRIPT, D.objs.archive, (uint32_t)g->prelude);
		cinema_shake(12, 3);
	}
	if (t < SEAL_TITLE || !there) return false;
	if (caller_here()) boss_title_unknown();
	else boss_title(g->navi, g->version, -1);
	return true;
}

/* A map re-entered on CONTINUE starts its objects from their flags,
 * including a run from a build which had no barrier. */
void boss_stage_gate(bool shut) {
	if (layer.arena_gate.kind != BLOCK_ARENA) return;
	if (shut) flag_set(BLOCK_PRESENT_FLAG + ARENA_SLOT);
	else flag_clear(BLOCK_PRESENT_FLAG + ARENA_SLOT);
}

static struct {
	int phase, strength, shadow;
} S;

/* A smooth start and stop, 0 to 256. */
static int ramp(int t, int duration) {
	if (t <= 0) return 0;
	if (t >= duration) return 256;
	int u = t * 256 / duration;
	return u * u * (768 - 2 * u) / 65536;
}

/* Nebula Grey alone draws the field into darkness with his tremors.
 * The clock is his beam's, independent of the camera's travel. */
void boss_stage_shadow(int age, int half, int peak) {
	S.shadow = peak * ramp(half - abs(half - age), half) / 256;
}

/* The door and the rivals are the two marks for the camera. On a
 * guardian's square, keep MegaMan in the shot with the warp. On the
 * larger octagon, look all the way down the passage before sweeping
 * back. Leave the tallest poses room under the upper bar. */
static void frame_arena(const GuardianStage *g, int path, int t) {
	int dx = D.objs.exit_x - g->x, dy = D.objs.exit_y - g->y;
	int door = super_grand(g->navi) ? 12 : 8;   /* sixteenths of the way to the pad */
	int headroom = 8;
	if (g->navi == GUARDIAN_GROUNDMAN || g->navi == 28) headroom = 13;   /* GroundMan's drill, KnightMan's mace */
	if (S.phase == ARENA_AFTER || S.phase == ARENA_FALL || S.phase == ARENA_DROP) headroom = 0;
	if (guardian_giant(g->navi)) {
		/* Keep MegaMan's feet above the chat, then look back up. */
		int room = 256;
		if (S.phase == ARENA_TITLE) room = ramp(cinema_title_left(), 18);
		if (S.phase == ARENA_AFTER) room = ramp(SEAL_SILENCE - t, 18);
		if (S.phase == ARENA_FALL) room = ramp(t, GIANT_RECOIL);
		int high = g->navi == GUARDIAN_BN4_DUO ? 31 : 27;
		headroom = 6 + (high - 6) * room / 256;
	}
	/* Leave room on the side he looks towards. The two actors share
	 * a screen height, so shifting both axes only moves us sideways. */
	/* Gregar's tail reaches a hundred pixels behind him. */
	int margin = g->navi == SUPER_CYBEAST ? 9 : 3;
	int across = headroom && g->stand_face >= 0 ? (g->stand_x - g->x) * (256 - path) / (256 * margin) : 0;
	if ((S.phase == ARENA_FALL || S.phase == ARENA_DROP) && g->stand_face >= 0) across = caller_lean(g->stand_x - g->x);
	int x = g->x + across + headroom + (dx * door / 16 - headroom) * path / 256;
	int y = g->y + across - headroom + (dy * door / 16 + headroom) * path / 256;
	camera_focus(x, y, S.strength);
}

/* Track the barrier to the login beam, the stone before it cracks,
 * or the centre of the Nest well before the beast rises. */
void boss_stage_frame(int phase, int t) {
	ambush_stage(phase, t);
	caller_stage(phase, t);
	if (phase == ARENA_OFF && !S.phase) return;
	S.phase = phase;
	const GuardianStage *g = &D.objs.guardian;
	bool giant = guardian_giant(g->navi);
	/* A shadow borrows the name but stages its own body. */
	boss_actor_frame(g->navi, g->version, ambush_active() ? ARENA_OFF : phase, t);
	if (phase != ARENA_SEAL && phase != ARENA_FALL) S.shadow = 0;
	if (!phase) { camera_focus(0, 0, 0); return; }
	int path = 0;
	switch (phase) {
	case ARENA_SEAL: {
		int back = g->navi == SUPER_CYBEAST ? 92 : g->navi == SUPER_BASS && guardian_known(g->navi) ? 56 : SEAL_LAND;
		S.strength = ramp(t, back < 60 ? 22 : SEAL_LOCK);
		path = ramp(back - t, back < 60 ? 24 : back - 48);
		break;
	}
	case ARENA_TITLE: S.strength = giant ? 256 : ramp(cinema_title_left(), 26); break;
	case ARENA_AFTER: S.strength = giant ? 256 : ramp(t, 32); break;
	case ARENA_FALL: S.strength = 256; break;
	case ARENA_DROP: S.strength = ramp(SEAL_HANDOFF - t, SEAL_HANDOFF); break;
	case ARENA_OPEN:
		S.strength = ramp(t, SEAL_OPEN - 6) * ramp(SEAL_END - t, 24) / 256;
		path = 256;
		break;
	}
	frame_arena(g, path, t);
}

void boss_stage_describe(FILE *f) {
	static const char *const phases[] = { "off", "approach", "pose", "defeated", "logout", "crystal", "opening" };
	fprintf(f, "staging %s\n", phases[S.phase]);
	fprintf(f, "vignette %s\n", S.shadow ? "dark" : "clear");
	caller_describe(f);
	const GuardianStage *g = &D.objs.guardian;
	if (guardian_battle_body(g->navi)) boss_actor_describe(f, g->stand_x < g->x);
	if (layer.arena_gate.kind == BLOCK_ARENA)
		fprintf(f, "barrier %s\n", flag_get(BLOCK_PRESENT_FLAG + ARENA_SLOT) ? "shut" : "open");
}

/* A wide, soft edge around the flame. Nothing covers the actor. */
static void shade(SDL_Point p, int radius, int alpha) {
	SDL_Rect side[2 * CORE_H];
	int n = 0;
	for (int k = 0; k < CORE_H; ++k) {
		int y = P.core_y + k, dy = abs(y - p.y + 16);
		int r = dy < radius ? radius - dy * dy / radius : 0;
		if (r <= 0) {
			if (n > 0 && side[n - 1].x == P.core_x && side[n - 1].w == CORE_W && side[n - 1].y + side[n - 1].h == y)
				++side[n - 1].h;
			else side[n++] = (SDL_Rect){ P.core_x, y, CORE_W, 1 };
		} else {
			int left = p.x - P.core_x - r, right = P.core_x + CORE_W - p.x - r;
			if (left > 0) side[n++] = (SDL_Rect){ P.core_x, y, left > CORE_W ? CORE_W : left, 1 };
			if (right > 0) side[n++] = (SDL_Rect){ right > CORE_W ? P.core_x : p.x + r, y, right > CORE_W ? CORE_W : right, 1 };
		}
	}
	fill_rects(side, n, rgba(16, 4, 36, alpha));
}

void boss_stage_draw(int chat_top, int bar) {
	ambush_draw(chat_top, bar);
	if ((!S.shadow && !boss_actor_visible()) || !D.active || D.town || D.warping || D.map_shown) return;
	const GuardianStage *g = &D.objs.guardian;
	SDL_Point p = cinema_point(g->x, g->y, g->z);
	if (S.shadow && !seen.chat) {
#if LEAN_FEW_SPARKS
		int a = S.shadow * 2;
		if (a > 220) a = 220;
		shade(p, 96 - S.shadow, a);
		shade(p, 96 - S.shadow + 36, a);
#else
		for (int i = 0; i < 5; ++i) shade(p, 96 - S.shadow + 15 * i, S.shadow);
#endif
	}
	boss_actor_draw(p, g->stand_x < g->x, bar, seen.chat ? chat_top : CORE_H - bar);
}
