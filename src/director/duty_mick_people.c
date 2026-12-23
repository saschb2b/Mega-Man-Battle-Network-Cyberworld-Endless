/* Who is in the dark corner (duty_mick_draw.h): as much of them as they
 * dare to show, and their eyes over the dark, which say how they feel. */
#include "duty_mick_draw.h"

#include <stdlib.h>

#include "bn6_expression.h"
#include "cafe_game.h"
#include "duty.h"
#include "gfx.h"
#include "people.h"
#include "pet_look.h"

enum { AIR = 14, SEATED_UP = 13 };   /* frames of the jump before they run; how high the one on his seat sits */

void mick_navi(int face, int pal, int pose, int frame, int x, int y) {
	Sprite *s = sprite_get(SPR_NPC, face);
	int n = s ? sprite_frame_count(s, pose) : 0;
	if (n) sprite_draw_frame(s, pose, frame % n, x, y, false, pal, FX_NO_SHADOW);
}

/* The first two look alike but for their colour, tonight's one is the Navi
 * GutsMan will find. */
int mick_face(const MickRoom *m, const MickShy *s) {
	int i = (int)(s - m->shy);
	return i < 2 ? FACE_NAVI : i > 2 ? FACE_NAVI_BROWN : patrol_passenger_face(m->tonight);   /* (his brother is in brown) */
}

/* Blue and rose, or green where tonight's one is in rose. (BN6's orange is
 * too near to the red of Mick's Navi.) */
static int colour(const MickRoom *m, const MickShy *s) {
	enum { GREEN = 0, ROSE = 2, BLUE = 4 };
	int i = (int)(s - m->shy);
	if (i > 1) return people_field_palette(mick_face(m, s));
	return SPRITE_PAL_GROUP + (!i ? BLUE : patrol_passenger_face(m->tonight) == FACE_NAVI_ROSE ? GREEN : ROSE);
}

void mick_sit(int face, int pal, int pose, int x, int y, int jump) {
	SDL_Rect body = { x - 20, y - 60 - jump, 40, 57 }, boots = { x - 20, y - 3 - jump, 40, 12 };
	cafe_blob(x, y + 1);
	cafe_clip(&body);
	mick_navi(face, pal, pose, 0, x, y + 6 - jump);
	cafe_clip(&boots);
	mick_navi(face, pal, 4, 0, x, y - jump);
	cafe_clip(NULL);
}

static int hop(int t) { return t > 0 && t < AIR ? t * (AIR - t) / 4 : 0; }

static void puff(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_SMOKE);
	if (t >= 0 && t / 2 < sprite_frame_count(s, 0)) sprite_draw_frame(s, 0, t / 2, x, y, false, 0, FX_NO_SHADOW);
}

/* Whether anybody gives themselves away just now, left (-1) or right (1)
 * of `x`: whoever is out looks round at it. And at the end they all watch
 * tonight's one march off. */
static int heard(const MickRoom *m, int x) {
	for (int i = 0; i < m->people; ++i) {
		const MickShy *s = &m->shy[i];
		if (s->doing == SHY_RUNNING || s->doing >= SHY_WRONG || (s->doing == SHY_HIDING && s->left && s->clue && s->way != WAY_ASLEEP && s->way != WAY_MAP))
			return s->x / MICK_PX < x ? -1 : 1;
	}
	return 0;
}

static int turned(int side) { return side < 0 ? 6 : side > 0 ? 2 : 4; }

/* They hold up what they kept safe in there. The one with the box has to
 * take it off first. */
static void trophy(const MickShy *s, int x, int y) {
	int t = s->doing != SHY_SAFE ? 8 : s->way == WAY_PRESENT ? s->age - MICK_UNPACK : s->age;
	if (t >= 0) mick_program(s->prize - 1, x, y - 32 + 2 * SDL_max(8 - t, 0));
}

/* In the open, on their feet */
static void walker(const MickRoom *m, const MickShy *s, int x, int y) {
	int u = x + s->x / MICK_PX, v = y + s->y / MICK_PX, jump = 0, pose = 8 + s->face, frame = s->step / (5 * MICK_PX);
	int face = mick_face(m, s), pal = colour(m, s), won = mick_won(m);
	bool there = s->leg >= s->legs;
	switch (s->doing) {
	case SHY_RUNNING: if (s->age < AIR && !s->sneaks) { jump = hop(s->age); pose = 4; } break;
	case SHY_COMING: if (s->way == WAY_SEAT && s->age < 10) jump = SEATED_UP * (10 - s->age) / 10; break;
	case SHY_SAFE: pose = won ? turned(heard(m, s->x / MICK_PX)) : 4; frame = 0; jump = cafe_cheer(s->way == WAY_PRESENT ? SDL_max(s->age - MICK_UNPACK, 0) : s->age); break;
	case SHY_SEATED:
		mick_sit(face, pal, turned(heard(m, s->x / MICK_PX)), u, v, won ? cafe_cheer(won + 5 * s->seat) : 0);
		if (s->way == WAY_GUIDE) mick_prop_before(m, s, u, v);
		return;
	case SHY_WRONG: if (there) { pose = s->age / 12 % 2 ? 2 : 6; frame = 0; } break;
	case SHY_HOME: if (there) return; break;
	default: break;
	}
	cafe_blob(u, v);
	mick_prop_behind(m, s, u, v);
	mick_navi(face, pal, pose, frame, u, v - jump);
	mick_prop_before(m, s, u, v - jump);
	if ((s->doing == SHY_SAFE || s->doing == SHY_LEAVING) && s->prize) trophy(s, u, v - jump);
}

void mick_laid(const MickRoom *m, const MickShy *s, int x, int y) {
	int dx = s->put.x - s->from.x, dy = s->put.y - s->from.y, all = 12 + abs(dx) / 5 + dy / 8, t = SDL_min(m->tick - s->laid, all);
	mick_program(s->prize - 1, x + s->from.x + dx * t / all, y + s->from.y + dy * t / all - all * t * (all - t) / (all * all) * 3 / 2);
}

/* How far over their thing they look */
static int risen(const MickShy *s) {
	if (s->wince) return 0;
	int up = s->nerve > MICK_PEEK ? (s->nerve - MICK_PEEK) / 12 : 0;
	if (s->left && s->clue == CLUE_EYES) up = SDL_max(up, SDL_min(SDL_min(s->left, 84 - s->left), 8));
	if (s->way == WAY_GUIDE && s->count) up = 13;
	return SDL_min(up, 13);
}

/* One foot in the dark, and back again */
static int toe(const MickRoom *m, const MickShy *s) {
	if (!s->left || s->clue != CLUE_TOE) return 0;
	return mick_thing_half(m->spot[s->spot].thing) - 7 + SDL_min(SDL_min(s->left / 3, (64 - s->left) / 3), 6);
}

/* Somebody behind something */
static void hider(const MickRoom *m, const MickShy *s, int x, int y) {
	const MickPoint at = m->spot[s->spot].at;
	int top = mick_thing_top(m->spot[s->spot].thing), up = risen(s), out = mick_out(s), foot = toe(m, s);
	int u = x + at.x, feet = y + at.y - 9, face = mick_face(m, s), pal = colour(m, s);
	mick_prop_behind(m, s, u, feet);
	if (foot) {
		SDL_Rect low = { x, feet - 2, 240, 9 };
		cafe_clip(&low);
		mick_navi(face, pal, 4, 0, u + s->side * foot, feet);
		cafe_clip(NULL);
	}
	if (!up && !out) return;
	/* (on their toes, or down on their knees: the head comes over the top) */
	int sink = out > 4 ? 0 : 41 - (top + up), pose = 4;
	if (out) pose = 8 + (s->side > 0 ? 2 : 6);
	else if (s->nerve > MICK_LOOK) pose = (s->nerve - MICK_LOOK) / 80 == 0 ? 5 : (s->nerve - MICK_LOOK) / 80 == 1 ? 3 : 4;
	SDL_Rect clip = { x, y, 240, at.y - 3 };
	if (!out) cafe_clip(&clip);
	mick_navi(face, pal, pose, out / 5, u + s->side * out, feet + sink);
	cafe_clip(NULL);
}

/* Out in the open from the start: under a box, behind a map, on a crate */
static void stander(const MickRoom *m, const MickShy *s, int x, int y) {
	int u = x + s->x / MICK_PX, v = y + s->y / MICK_PX, face = mick_face(m, s), pal = colour(m, s);
	bool walks = s->way == WAY_PRESENT && s->leg < s->legs;
	cafe_blob(u, v);
	mick_prop_behind(m, s, u, v);
	if (s->way == WAY_SEAT) mick_navi(face, pal, 4, 0, u, v - SEATED_UP);
	else mick_navi(face, pal, walks ? 8 + s->face : 4, s->step / (5 * MICK_PX), u, v);
	mick_prop_before(m, s, u, v);
}

void mick_somebody(const MickRoom *m, const MickShy *s, int x, int y) {
	if (s->doing != SHY_HIDING) walker(m, s, x, y);
	else if (s->spot < MICK_SPOTS) hider(m, s, x, y);
	else stander(m, s, x, y);
}

/* ---- eyes ---- */

enum { SHUT, THIN, ROUND, BIG };
/* The pupils (px, py) off their middle, white all round them */
static void eyes(int x, int y, int how, int px, int py) {
	int h = how == THIN ? 2 : how == ROUND ? 5 : 7, w = how == BIG ? 6 : 5;
	for (int i = 0; i < 2; ++i) {
		int u = i ? x + 1 : x - w;
		if (how == SHUT) {   /* > < */
			for (int k = 0; k < 3; ++k) {
				fill_rect(i ? u + 3 - k : u + 1 + k, y - 3 + k, 2, 2, LOOK_TEXT);
				fill_rect(i ? u + 3 - k : u + 1 + k, y + 1 - k, 2, 2, LOOK_TEXT);
			}
			continue;
		}
		fill_rect(u - 1, y - h / 2 - 1, w + 2, h + 2, LOOK_EXIT);
		fill_rect(u, y - h / 2, w, h, LOOK_TEXT);
		if (how != THIN) for (int k = 0; k < 4; ++k) fill_rect(u + k % 2 * (w - 1), y - h / 2 + k / 2 * (h - 1), 1, 1, LOOK_EXIT);
		int at = how == BIG ? 2 + px : px > 0 ? 2 : 1;
		fill_rect(u + at, y - 1 + (how == THIN ? 0 : py), 2, how == BIG ? 3 : 2, LOOK_EXIT);
	}
}

/* Over the top of their thing, or beside it as soon as they step out */
MickPoint mick_look_from(const MickRoom *m, const MickShy *s) {
	int u = s->x / MICK_PX, v = s->y / MICK_PX - 22;
	if (s->doing == SHY_HIDING && s->spot < MICK_SPOTS) {
		int out = mick_out(s);
		if (out <= 4) v = mick_eyes_at(s);
		u += s->side * out;
	} else if (s->doing == SHY_HIDING && s->way == WAY_SEAT) v -= SEATED_UP;
	return (MickPoint){ (int16_t)u, (int16_t)v };
}

/* How wide open they are, -1 not to be seen */
static int lids(const MickRoom *m, const MickShy *s, bool dark) {
	bool look = s->left && s->clue == CLUE_EYES;
	if (dark) return (m->over + 23 * (int)(s - m->shy)) % 60 < 6 ? -1 : BIG;
	if (s->way == WAY_PRESENT || (s->way == WAY_MAP && !look)) return -1;
	if (s->wince) return SHUT;
	if (s->nerve > MICK_LOOK) return BIG;
	if (s->nerve > MICK_PEEK || (s->way == WAY_GUIDE && s->count) || s->way == WAY_SEAT) return s->left % 90 == 1 ? THIN : ROUND;
	if (s->nerve > 60) return THIN;
	return look && s->left % 34 >= 5 ? ROUND : -1;
}

/* Shut tight, a thin wary line, big and round: nothing else says how near
 * somebody is to coming out. */
static void glance(const MickRoom *m, const MickShy *s, int x, int y) {
	const MickPoint from = mick_look_from(m, s);
	bool dark = m->over && mick_pool(m) == 0;
	int u = x + from.x, v = y + from.y, how = lids(m, s, dark), turn = (s->nerve - MICK_LOOK) / 80;
	int px = m->x > s->x + 20 * MICK_PX ? 1 : m->x < s->x - 20 * MICK_PX ? -1 : 0, py = !dark && m->y / MICK_PX > s->y / MICK_PX + 12;
	if (s->doing == SHY_RUNNING) {
		if (s->sneaks) eyes(u, v - s->age / 13 % 2, ROUND, px, py);
		else eyes(u, v - (s->age < AIR ? hop(s->age) : s->age / 4 % 2), BIG, 0, 0);
		return;
	}
	if (s->nerve > MICK_LOOK && s->nerve < MICK_TOE && turn < 2) px = turn ? 1 : -1;
	if (how >= 0) eyes(u, v, how, px, py);
}

/* BN6's own "!!" over whoever is off */
static void alarmed(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_BURST);
	if (t / 3 < sprite_frame_count(s, 0)) sprite_draw_frame(s, 0, t / 3, x, y, false, 0, FX_NO_SHADOW | FX_HALF);
}

void mick_eyes(const MickRoom *m, int x, int y) {
	for (int i = 0; i < m->people; ++i) {
		const MickShy *s = &m->shy[i];
		int u = x + s->x / MICK_PX, v = y + s->y / MICK_PX;
		if (s->doing == SHY_SAFE && s->way == WAY_PRESENT)
			for (int k = -1; k <= 1; ++k) puff(u + 9 * k, v - 44 - 6 * (k == 0), s->age - MICK_UNPACK + 3);   /* (and the box is gone) */
		if (s->doing > SHY_RUNNING) continue;
		glance(m, s, x, y);
		mick_prop_over(m, s, u, v);
		if (s->doing == SHY_RUNNING && !s->sneaks) {
			puff(u, v, s->age - AIR);
			alarmed(u + 12, v - 34, s->age);
		}
		if (s->doing == SHY_HIDING && s->clue == CLUE_SNEEZE && s->left) puff(u + s->side * 16, v - 14, 60 - s->left);
	}
	if (!m->over || mick_pool(m) || mick_won(m)) return;
	/* (the lamp is empty, and everybody looks at everybody) */
	if (m->over % 70 > 5) eyes(x + MICK_NAVI_X, y + MICK_FRONT - 16, ROUND, 1, 0);
	if ((m->over + 30) % 70 > 5) eyes(x + MICK_MEGA_X, y + MICK_FRONT - 18, ROUND, -1, 0);
}

/* ---- the front row ---- */

static int guest_x(int i) {
	static const int at[] = { 194, 22, 218 };
	return at[i % 3];
}

static void lamp(int x, int y, bool on) {
	fill_rect(x - 2, y - 1, 5, 6, LOOK_EXIT);
	fill_rect(x - 1, y, 3, 4, LOOK_METAL);
	fill_rect(x - 2, y - 2, 5, 2, on ? LOOK_PANEL_GOLD : LOOK_METAL_LO);
}

static void mega(const MickRoom *m, int x, int y) {
	int aim = m->x / MICK_PX - MICK_MEGA_X, side = aim < -8 ? -1 : 1, won = mick_won(m), scared = m->tick - m->fright;
	int pose = aim > 24 ? 1 : aim < -24 ? 7 : 0, jump = 0, frame = 0, after = won ? heard(m, MICK_MEGA_X) : 0;
	if (after) pose = turned(after);
	else if (won) { pose = won > 8 ? BN6_OW_ANIM_ARMS_UP : 4; frame = won / 8; jump = cafe_cheer(won); }
	else if (m->over) pose = 4;
	else if (m->fright && scared < 24) { pose = BN6_OW_ANIM_STARTLED; jump = scared < 10 ? scared * (10 - scared) / 8 : 0; }
	cafe_blob(x, y);
	if (m->along) {
		/* (in hiding himself, and only his helmet looks out. He hops behind there, too) */
		mick_navi(FACE_MEGAMAN, 0, pose, frame, x, y - 6 - jump);
		mick_box(x, y + 4);
	} else mick_navi(FACE_MEGAMAN, 0, pose, frame, x, y - jump);
	if (!won) lamp(x + side * 9, y - 18 - jump, mick_pool(m) > 0);
}

void mick_front(const MickRoom *m, int x, int y) {
	int won = mick_won(m), side = m->sneezed && m->tick - m->sneezed < 50 ? -1 : 0;
	for (int i = 0, seat = 0; i < PATROL_PASSENGERS && seat < m->homes; ++i) {
		if (!duty_home(i)) continue;
		int u = guest_x(seat), face = patrol_passenger_face(i);
		mick_sit(face, people_field_palette(face), turned(heard(m, u)), x + u, y + MICK_FRONT, won ? cafe_cheer(won + 7 * ++seat) : 0);
		if (!won) ++seat;
	}
	mick_sit(FACE_MICK_NAVI, people_field_palette(FACE_MICK_NAVI), 4, x + MICK_NAVI_X, y + MICK_FRONT, won ? cafe_cheer(won + 3) : side ? 2 : 0);
	mega(m, x + MICK_MEGA_X, y + MICK_FRONT);
}
