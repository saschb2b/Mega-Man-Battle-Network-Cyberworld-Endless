/* A friend's scene over a layer (duty.h). The game stands still under it
 * with its song and the PET's, and goes on where it was. The wipe and the
 * songs' levels are the cafe's own games'. */
#include "duty.h"

#include "audio.h"
#include "cafe_game.h"
#include "cafe_music.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "platform.h"
#include "run_music.h"

static struct {
	const DutyStage *on;
	int open, close;      /* the wipes' frames */
	bool released;        /* the A that brought it up let go */
	uint32_t was;
	uint64_t seen;        /* the last frame it ran on */
} S;

bool duty_stage_up(void) { return S.on != NULL; }
bool director_duty_playing(void) { return duty_stage_up(); }
bool director_scene_shown(void) { return duty_stage_up() || cafe_game_playing(); }

void duty_stage_open(const DutyStage *s) {
	S = (__typeof__(S)){ .on = s, .was = ~0u, .seen = P.frame };
	run_music_rest();
	audio_sfx(SFX_CUSTOM_OPEN);
	cafe_music_song(s->game, s->song);
	if (s->open) s->open();
}

/* (from as far as the first wipe had come) */
void duty_stage_close(void) {
	if (!S.on || S.close) return;
	S.close = 1 + WIPE - S.open;
	cafe_music_close();
}

void duty_stage_song(int game, int song) { cafe_music_song(game, song); }
void duty_stage_result(int result) { cafe_music_result(result); }

void director_duty_shut(void) {
	const DutyStage *s = S.on;
	S.on = NULL;
	if (!s) return;
	cafe_music_stop();
	if (s->shut) s->shut();
}

void director_duty_keys(uint32_t keys) {
	/* (a key still down from a menu that held the game was meant for it) */
	if (P.frame > S.seen + 1) S.was = ~0u;
	S.seen = P.frame;
	uint32_t press = keys & ~S.was;
	S.was = keys;
	if (!(keys & KEY_A)) S.released = true;
	if (S.close) {
		if (++S.close <= WIPE) return;
		D.duel_hush = keys;   /* (what is held now is none of the map's) */
		director_duty_shut();
	} else if (S.open < WIPE) ++S.open;
	else S.on->play(S.released ? keys : keys & ~(uint32_t)KEY_A, press);
}

void director_draw_duty(void) {
	if (!S.on || !cafe_wipe_begin(S.open, S.close)) return;
	S.on->draw(P.core_x, P.core_y);
	cafe_wipe_end();
}
