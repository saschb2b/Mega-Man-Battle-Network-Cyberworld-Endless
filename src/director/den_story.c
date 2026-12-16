/* Three stories told through a resident's native attack. The pattern is
 * local to a completed visit. A quit leaves the very same deal waiting.
 * See docs/game/den-minigames/story-games.md. */
#include "den_game.h"

#include "audio.h"
#include "bn6_families.h"
#include "emu.h"

static unsigned deal(unsigned *seed, unsigned choices) {
	*seed = *seed * 1664525u + 1013904223u;
	return (*seed >> 12) % choices;
}

static unsigned square(int col, int row) {
	return 0x33u << (col + 4 * row);
}

/* Undo distinct casts from the lit manor. Each possible cast has
 * its own leading window in row order, so none can be left out. */
static void windows(DenGame *g) {
	DenManor *m = &g->manor;
	m->lights = 0xFFFF;
	int order[] = { 0, 2, 7, 1, 3, 4, 5, 6, 8 };
	unsigned seed = (unsigned)g->round;
	int casts = !g->round ? 3 : 4 + (int)deal(&seed, 3);
	m->par = casts;
	for (int i = 0; i < casts; ++i) {
		int j = g->round ? i + (int)deal(&seed, 9 - i) : i;
		int k = order[j];
		order[j] = order[i];
		m->lights ^= square(k % 3, k / 3);
	}
}

int den_window_count(const DenGame *g) {
	int count = 0;
	for (unsigned bits = g->manor.lights; bits; bits &= bits - 1) ++count;
	return count;
}

static bool ignite(DenGame *g) {
	DenManor *m = &g->manor;
	++m->cast;
	if (m->cast == 16) {
		m->lights ^= square(m->col, m->row);
		++m->moves;
		g->hits = den_window_count(g);
		g->points = 10 * g->hits;
		anim_play(&g->host, g->host.spr, BN6_CANDLE_FLARE);
		audio_sfx(SFX_FLAME);
	}
	if (m->cast == 30) anim_play(&g->host, g->host.spr, BN6_CANDLE_RISE);
	if (m->cast < 55) return false;
	m->cast = 0;
	if (m->lights == 0xFFFF) {
		g->points += 80 - 10 * (m->moves - m->par);
		anim_play(&g->host, g->host.spr, BN6_CANDLE_BURN);
		return true;
	}
	anim_play(&g->host, g->host.spr, 0);
	return m->moves == WICKS;
}

static bool manor(DenGame *g, uint32_t now) {
	DenManor *m = &g->manor;
	if (m->cast) return ignite(g);
	int u = m->col, v = m->row;
	if ((now & KEY_UP) && v) --m->row;
	if ((now & KEY_DOWN) && v < 2) ++m->row;
	if ((now & KEY_LEFT) && u) --m->col;
	if ((now & KEY_RIGHT) && u < 2) ++m->col;
	if (now & KEY_A) {
		m->cast = 1;
		anim_play(&g->host, g->host.spr, BN6_CANDLE_BOW);
		audio_sfx(SFX_CHARGE_START);
	} else if (u != m->col || v != m->row) audio_sfx(SFX_CURSOR);
	return false;
}

/* The near post belongs to both cuts. Later a pair outside its row
 * can be worth more than a full column. The opening never times out. */
static void formation(DenGame *g) {
	DenCastle *c = &g->castle;
	unsigned seed = (unsigned)g->round * 67u + (unsigned)c->wave * 113u;
	int n = c->wave;
	*c = (DenCastle){ .wave = n, .limit = 110 - 7 * n };
	c->gem[0] = 1;
	/* Balance the first four groups so every deal has the same ceiling. */
	bool along = n == 1;
	if (n == 2 || n == 3) along = (n == 3) != (bool)(g->round & 1);
	if (n >= 4) along = deal(&seed, 2) != 0;
	if (along) c->gem[3] = 1;
	else c->gem[1] = c->gem[2] = 1;
	if (n >= 4) {
		c->gem[3] = along ? 2 : 1;
		c->gem[1 + deal(&seed, 2)] = 1;
	}
	if (n >= 7) {
		c->gem[0] = 2;
		if (!along) {
			c->gem[1] = c->gem[2] = 0;
			c->gem[1 + deal(&seed, 2)] = 2;
		}
	}
	anim_play(&g->host, g->host.spr, 0);
	anim_play(&c->blade, g->host.spr, BN6_BLADE_IDLE);
}

static void slash(DenGame *g) {
	DenCastle *c = &g->castle;
	int across = c->gem[1] + c->gem[2], along = c->gem[3];
	int take = c->cut == WIDE ? across : along;
	bool best = take == (across > along ? across : along);
	g->chain = best ? g->chain + 1 : 0;
	if (best) ++g->hits;
	c->gain = (c->gem[0] + take) * 10 + 2 * g->chain;
	g->points += c->gain;
	audio_sfx(best ? SFX_HIT : SFX_GUARD);
}

static bool cutting(DenGame *g) {
	DenCastle *c = &g->castle;
	bool wide = c->cut == WIDE;
	int t = ++c->swing;
	if (t == 7) {
		anim_play(&g->host, g->host.spr, wide ? BN6_SWORD_WAIT : BN6_SWORD_HOLD);
		anim_play(&c->blade, c->blade.spr, wide ? BN6_BLADE_WAIT : BN6_BLADE_HOLD);
	}
	if (t == 12) {
		anim_play(&g->host, g->host.spr, wide ? BN6_SWORD_CUT : BN6_SWORD_STRIKE);
		anim_play(&c->blade, c->blade.spr, wide ? BN6_BLADE_CUT : BN6_BLADE_STRIKE);
		audio_sfx(SFX_SWORD);
	}
	if (t == 16) slash(g);
	if (t == 32) {
		anim_play(&g->host, g->host.spr, 0);
		anim_play(&c->blade, c->blade.spr, BN6_BLADE_IDLE);
	}
	if (t < 47) return false;
	if (++c->wave == GUARDS) return true;
	formation(g);
	return false;
}

static bool castle(DenGame *g, uint32_t now) {
	DenCastle *c = &g->castle;
	anim_update(&c->blade);
	if (c->cut) return cutting(g);
	uint32_t key = now & (KEY_UP | KEY_RIGHT);
	if (c->tick >= c->limit) {
		if (++c->tick < c->limit + 26) return false;
		if (++c->wave == GUARDS) return true;
		formation(g);
	} else if (key == KEY_UP || key == KEY_RIGHT) {
		bool wide = now & KEY_UP;
		c->cut = wide ? WIDE : LONG_CUT;
		c->swing = 1;
		g->started = true;
		anim_play(&g->host, g->host.spr, wide ? BN6_SWORD_HIGH : BN6_SWORD_LIFT);
		anim_play(&c->blade, c->blade.spr, wide ? BN6_BLADE_HIGH : BN6_BLADE_LIFT);
	} else if (g->started && ++c->tick == c->limit) {
		g->chain = 0;
		audio_sfx(SFX_ERROR);
	}
	return false;
}

/* One call grows a note at a time. Repeating a failed phrase can
 * recover it but never earns its earlier notes twice. */
static void chorus(DenGame *g) {
	DenSchool *s = &g->school;
	unsigned seed = (unsigned)g->round + 45;
	s->length = 2;
	s->lives = CHANCES;
	for (int d = 0; d < 4; ++d) anim_play(&s->fish[d], g->host.spr, 0);
	for (int i = 0; i < NOTES; ++i) {
		int note = (int)deal(&seed, 4);
		if (i && note == s->tune[i - 1] && (i < 4 || s->tune[i - 2] == note)) note = (note + 1) % 4;
		s->tune[i] = note;
	}
}

static void signal_fish(DenSchool *s, int dir) {
	static const int calls[] = { SFX_CHIP_CURSOR, SFX_SELECT, SFX_CURSOR, SFX_CHIP_SELECT };
	s->last = dir;
	s->flash = 25;
	anim_play(&s->fish[dir], s->fish[dir].spr, BN6_FISH_AIM);
	audio_sfx(calls[dir]);
}

static void shoal(DenSchool *s) {
	if (s->flash) --s->flash;
	for (int d = 0; d < 4; ++d) {
		Anim *a = &s->fish[d];
		anim_update(a);
		if (!a->done) continue;
		int next = a->anim == BN6_FISH_AIM ? BN6_FISH_SHOOT : a->anim == BN6_FISH_SHOOT ? BN6_FISH_RECOVER : 0;
		anim_play(a, a->spr, next);
	}
}

static void echo(DenSchool *s, int mode) {
	s->mode = mode;
	s->age = s->index = 0;
}

static void listen(DenSchool *s) {
	int beat = 46 - 3 * s->length;
	if (s->age == 1) signal_fish(s, s->tune[s->index]);
	if (s->age < beat) return;
	s->age = 0;
	if (++s->index == s->length) {
		echo(s, ECHO_REPLY);
		audio_sfx(SFX_GAUGE_FULL);
	}
}

static void reply(DenGame *g, uint32_t now) {
	DenSchool *s = &g->school;
	uint32_t key = now & (KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT);
	if (!key || (key & (key - 1))) return;
	int d = key == KEY_UP ? 0 : key == KEY_RIGHT ? 1 : key == KEY_DOWN ? 2 : 3;
	if (d != s->tune[s->index]) {
		--s->lives;
		s->last = s->tune[s->index];
		s->flash = 39;
		s->mode = ECHO_MISS;
		s->age = 0;
		audio_sfx(SFX_ERROR);
		return;
	}
	signal_fish(s, d);
	++s->index;
	int reached = (s->length - 1) * s->length / 2 - 1 + s->index;
	if (reached > g->hits) g->hits = reached;
	g->points = g->hits * 10;
	if (s->index == s->length) {
		echo(s, ECHO_DONE);
		for (int i = 0; i < 4; ++i) anim_play(&s->fish[i], g->host.spr, BN6_FISH_AIM);
	}
}

static bool school(DenGame *g, uint32_t now) {
	DenSchool *s = &g->school;
	shoal(s);
	if (s->age < 60) ++s->age;
	switch (s->mode) {
	case ECHO_READY:
		if (now & KEY_A) { echo(s, ECHO_WATCH); audio_sfx(SFX_CONFIRM); }
		break;
	case ECHO_WATCH: listen(s); break;
	case ECHO_REPLY: reply(g, now); break;
	case ECHO_MISS:
		if (s->age >= 58) {
			if (!s->lives) return true;
			echo(s, ECHO_WATCH);
		}
		break;
	case ECHO_DONE:
		if (s->age == 16) audio_sfx(SFX_WAVE);
		if (s->age >= 55) {
			if (s->length == NOTES) return true;
			++s->length;
			echo(s, ECHO_WATCH);
		}
		break;
	}
	return false;
}

void den_story_start(DenGame *g) {
	if (g->ai == MANOR) windows(g);
	else if (g->ai == CASTLE) formation(g);
	else if (g->ai == SCHOOL) chorus(g);
	else den_trip_start(g);
}

bool den_story_play(DenGame *g, uint32_t now, uint32_t held) {
	if (g->phase < 0) ++g->phase;
	if (g->phase < 0) return false;
	if (g->ai == MANOR) return manor(g, now);
	if (g->ai == CASTLE) return castle(g, now);
	if (g->ai == SCHOOL) return school(g, now);
	return den_trip_play(g, now, held);
}

void den_story_describe(const DenGame *g, FILE *f) {
	fprintf(f, "story %d best %d round %d care %d\n", g->points, den_game_best(g->ai), g->round,
		partner_care_count(g->ai));
	if (g->ai == MANOR) {
		const DenManor *m = &g->manor;
		fprintf(f, "manor %d lit %d at %d %d moves %d cast %d\n", m->lights, den_window_count(g), m->col, m->row, m->moves, m->cast);
	} else if (g->ai == CASTLE) {
		const DenCastle *c = &g->castle;
		fprintf(f, "castle %d cut %d swing %d time %d wide %d long %d streak %d\n", c->wave, c->cut, c->swing, c->tick,
			c->gem[1] + c->gem[2], c->gem[3], g->chain);
	} else if (g->ai == SCHOOL) {
		const DenSchool *s = &g->school;
		fprintf(f, "school %d notes %d step %d lives %d signal %d flash %d\n", s->mode, s->length, s->index, s->lives, s->last, s->flash);
	} else den_trip_describe(g, f);
}
