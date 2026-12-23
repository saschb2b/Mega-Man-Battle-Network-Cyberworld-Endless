/* The twelve ways to hide (duty_mick.h). Each of them wants something else
 * from the light, and nobody says so. */
#include "duty_mick.h"

#include "audio.h"

/* What a way is made of. `eyes` they look at the light from the dark. */
enum { KINDS_ALL = 1 << CLUE_TOE | 1 << CLUE_SNEEZE | 1 << CLUE_WOBBLE };

static bool still(void) { return !mick_room()->speed; }

/* Eek, and off to another place */
static bool fled(MickShy *s, int d) {
	if (!mick_caught(s, d)) return false;
	mick_say(SAY_EEK, (int)(s - mick_room()->shy));
	mick_run(s, true);
	return true;
}

static void done(MickShy *s) { if (s->nerve >= MICK_NERVE) mick_come(s); }

/* Like anybody: beside them and still */
static void shy(MickShy *s, int d) {
	if (fled(s, d)) return;
	mick_dare(s, d, s->colour ? 224 : 256);
	mick_clues(s, d, KINDS_ALL);
	done(s);
	mick_sneak(s, d);
}

/* NOBODY HERE, says his sign. He only looks out for somebody who reads it. */
static void sign(MickShy *s, int d) {
	MickPoint at = mick_room()->sign;
	if (fled(s, d)) return;
	int read = mick_away(at.x, at.y - 12);
	if (read < MICK_NEAR - 10 && still()) s->nerve += 9;
	else if (s->nerve > 4) s->nerve -= 4;
	done(s);
}

/* Fast asleep. He needs the light right in his face. */
static void asleep(MickShy *s, int d) {
	s->clue = CLUE_CALL;
	s->left = 2;
	if (d < MICK_ON + 4) s->nerve += 10;
	else if (s->nerve) s->nerve -= s->nerve > 6 ? 6 : s->nerve;
	done(s);
}

/* A box with a bow and two feet. In the dark it goes for a walk, beside a
 * light that keeps still it comes closer by itself. */
static void present(MickShy *s, int d) {
	const MickRoom *m = mick_room();
	if (fled(s, d)) return;
	if (d > MICK_NEAR + 14) {
		s->count = 0;
		if (s->timer-- > 0) return;
		if (s->leg >= s->legs) {
			s->timer = 100 + mick_dice(80);
			int row = mick_lane(s->y / MICK_PX), x = 60 + 60 * mick_dice(3) + (row == 1 ? 30 : 0);
			mick_route(s, row, row, (MickPoint){ (int16_t)x, (int16_t)(s->y / MICK_PX) });
		}
		mick_walk(s, 120);
		return;
	}
	if (!still()) { s->count = s->nerve = 0; s->legs = s->leg; return; }
	if (++s->count < 24) return;
	if (s->count == 24) {
		int to = mick_lane(m->y / MICK_PX);
		s->nerve = MICK_PEEK;
		mick_route(s, mick_lane(s->y / MICK_PX), to, (MickPoint){ (int16_t)(m->x / MICK_PX), (int16_t)(70 + 28 * to) });
	}
	s->lit = 0;
	mick_walk(s, 100);
	if (s->leg >= s->legs) mick_come(s);
}

/* If he can't see you, you can't see him. Now and then he looks over the
 * edge of his map. */
static void map(MickShy *s, int d) {
	enum { UP = 130, LOOK = 60 };
	int t = s->timer++ % (UP + LOOK);
	s->clue = t >= UP ? CLUE_EYES : CLUE_CALL;
	s->left = 2;
	if (t < UP) { s->lit = 0; return; }
	if (d < MICK_ON) { fled(s, d); return; }
	if (d < MICK_NEAR && still()) s->nerve += 9;
	done(s);
}

/* "Are they gone yet?" Only when they are. With the light beside him he
 * shuts his eyes and asks again. */
static void gone(MickShy *s, int d) {
	if (fled(s, d)) return;
	bool here = d < MICK_NEAR + 14;
	if (here && !s->count) { s->count = 1; s->timer = 40; }
	if (!s->count) { mick_clues(s, d, KINDS_ALL); return; }
	s->wince = here ? 2 : 0;
	if (!here) s->nerve += 7;
	else if (s->nerve) s->nerve -= s->nerve > 9 ? 9 : s->nerve;
	if (s->timer-- <= 0) {
		s->timer = 170;
		mick_say(SAY_CALL, (int)(s - mick_room()->shy));
	}
	done(s);
}

/* Sits there in the open. Nobody has asked him yet. */
static void seat(MickShy *s, int d) {
	if (d < MICK_ON + 4) s->nerve += 20;
	else if (s->nerve) s->nerve -= s->nerve > 8 ? 8 : s->nerve;
	done(s);
}

/* She can't help it, there goes the flash, and everybody ducks. */
static void photo(MickShy *s, int d) {
	MickRoom *m = mick_way_room();
	if (fled(s, d)) return;
	mick_dare(s, d, 256);
	bool cheese = s->nerve > MICK_TOE && !s->count;
	if (cheese) ++s->count;
	if (cheese || --s->timer <= 0) {
		s->timer = 280 + mick_dice(80);
		m->flash = 26;
		audio_sfx(SFX_REVEAL);
		for (int i = 0; i < m->people; ++i) {
			MickShy *o = &m->shy[i];
			if (o->doing != SHY_HIDING) continue;
			o->nerve = o->nerve > 300 ? o->nerve - 300 : 0;
			o->clue = CLUE_EYES;
			o->left = 50;
		}
	}
	mick_clues(s, d, 0);
	done(s);
	mick_sneak(s, d);
}

/* One more round! Being found is the fun of it. */
static void more(MickShy *s, int d) {
	mick_clues(s, d, 1 << CLUE_CALL);
	if (!mick_caught(s, d)) return;
	if (++s->count >= 3) { mick_come(s); return; }
	mick_say(SAY_FOUND, (int)(s - mick_room()->shy));
	mick_run(s, false);
}

/* The one only dares if the other one does: the light has to be between
 * them, and says who is alone in it. */
static void brothers(MickShy *s, int d) {
	MickRoom *m = mick_way_room();
	int i = (int)(s - m->shy);
	MickShy *o = &m->shy[5 - i];
	if (o->doing != SHY_HIDING) {
		/* (he can't stay behind alone) */
		if (o->doing >= SHY_COMING) mick_come(s);
		else mick_clues(s, d, KINDS_ALL);
		return;
	}
	int other = mick_gap(o);
	if (fled(s, d)) { mick_run(o, false); return; }
	int far = d > other ? d : other;
	if (far < MICK_NEAR + 8) {
		if (still()) s->nerve += 6;
		else if (s->nerve > 5) s->nerve -= 5;
		s->timer = 0;
	} else {
		if (s->nerve > 3) s->nerve -= 3;
		s->timer = d < MICK_NEAR ? s->timer + 1 : 0;
		if (s->timer > 24 && s->nerve < MICK_PEEK - 20) s->nerve += 9;
		if (s->timer % 180 == 60) mick_say(SAY_CALL, i);
	}
	mick_clues(s, d, KINDS_ALL);
	done(s);
}

/* She hums when she's scared, higher and higher. */
static void singer(MickShy *s, int d) {
	if (fled(s, d)) return;
	mick_dare(s, d, 230);
	s->clue = s->wince ? CLUE_NONE : CLUE_CALL;
	s->left = 2;
	s->count = d < MICK_NEAR ? 3 : d < MICK_FAR ? 2 : 1;
	done(s);
	mick_sneak(s, d);
}

/* A huge shadow. Whoever doesn't budge hears him run out of breath. */
static void heel(MickShy *s, int d) {
	MickRoom *m = mick_way_room();
	if (fled(s, d)) return;
	if (d >= MICK_NEAR || m->closest != (int)(s - m->shy)) {
		s->timer = 0;
		s->count = 0;
		if (s->nerve > 5) s->nerve -= 5;
		mick_clues(s, d, 0);
		return;
	}
	s->left = 0;
	if (m->speed > 60 && s->timer > 10) {
		if (s->count) mick_say(SAY_LAUGH, (int)(s - m->shy));
		s->timer = s->count = s->nerve = 0;
		return;
	}
	if (++s->timer % 62 == 14 && s->count < 3) {
		++s->count;
		m->shake = 26 - 7 * s->count;
		mick_say(SAY_ROAR, (int)(s - m->shy));
		audio_sfx(SFX_EXPLODE);
	}
	s->nerve = MICK_NERVE * s->timer / 232;
	done(s);
}

/* "And on your left... nobody!" He can't stop. Whoever looks where he
 * points has him along by the third sight. */
static void guide(MickShy *s, int d) {
	enum { SIGHTS = 3, LONG_ENOUGH = 26 };
	MickRoom *m = mick_way_room();
	if (fled(s, d)) return;
	if (m->sight < 0) { m->sight = mick_sight(s); s->timer = s->count ? 20 : 70; s->lit = s->leg = 0; }
	if (--s->timer <= 0) {
		s->timer = 190;
		++s->leg;   /* (not the same thing twice in a row) */
		mick_say(SAY_CALL, (int)(s - m->shy));
	}
	if (m->sight >= 0 && s->timer < 189) {
		if (mick_off(m->sight) < MICK_POOL && m->speed <= 60) ++m->seen;
		if (m->seen > LONG_ENOUGH) { m->sight = -1; m->seen = 0; ++s->count; audio_sfx(SFX_STEP); }
	}
	mick_dare(s, d, 150);
	int proud = s->count * MICK_NERVE / SIGHTS;
	if (s->nerve < proud) s->nerve = proud;
	if (!s->count) mick_clues(s, d, 0);
	done(s);
}

void mick_way_begin(MickShy *s) {
	MickRoom *m = mick_way_room();
	s->timer = s->way == WAY_PHOTO ? 150 : 0;
	if (s->way == WAY_PRESENT) { s->count = 0; s->legs = s->leg = 0; }
	if (s->way == WAY_SEAT) m->sign = (MickPoint){ (int16_t)(s->x / MICK_PX), (int16_t)(s->y / MICK_PX) };   /* (his seat stays) */
	if (s->way != WAY_SIGN) return;
	MickPoint at = m->spot[s->spot].at;
	s->side = at.x < 120 ? 1 : -1;
	m->sign = (MickPoint){ (int16_t)(at.x + s->side * MICK_SIGN_AT), (int16_t)(at.y + 2) };
	m->lift = 0;
}

void mick_way_hide(MickShy *s) {
	static void (*const ways[MICK_WAYS])(MickShy *s, int d) = {
		[WAY_SIGN] = sign, [WAY_ASLEEP] = asleep, [WAY_PRESENT] = present, [WAY_MAP] = map, [WAY_GONE] = gone, [WAY_SEAT] = seat,
		[WAY_PHOTO] = photo, [WAY_MORE] = more, [WAY_BROTHERS] = brothers, [WAY_SINGER] = singer, [WAY_HEEL] = heel, [WAY_GUIDE] = guide,
		[WAY_SHY] = shy
	};
	ways[s->way](s, mick_gap(s));
}
