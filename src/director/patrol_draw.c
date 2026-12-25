/* The patrol on the map, and GutsMan on the other middle column of the
 * real Surrounded field. The battle owns the animation clock there. */
#include "patrol_crew.h"

#include <stdlib.h>
#include "bn6.h"
#include "cafe_game.h"
#include "director.h"
#include "duty.h"
#include "gfx.h"
#include "patrol_floor.h"
#include "patrol_props.h"
#include "people.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"
#include "voxel_ours.h"

static void pulse(int x, int y, int t);

/* (BN4 drew a black shadow into him, which flies as he does. Depth lighting has his own.) */
static void hammer(int x, int y, bool left, int t, int fly) {
	enum { BLOB_W = 40 };
	Sprite *s = cafe_gutsman();
	if (!s) return;
	bool swing = t >= 0 && t < 35;
	int pose = swing ? 6 : 0, frame = !swing || t < 6 ? 0 : t < 12 ? 1 : t < 16 ? 2 : t < 20 ? 3 : t < 26 ? 4 : 5;
	bool lit = voxel_ours_stands(&(VoxelFigure){ s, pose, frame, left, 0, fly, BLOB_W }, (SDL_Point){ x, y });
	sprite_draw_frame(s, pose, frame, x, y - fly, left, 0, lit ? FX_NO_SHADOW : 0);
}

void patrol_hammer_draw(const Patrol *p) {
	int t = p->swing, d = p->hammer;
	int x = P.core_x + 120 + 20 * d, y = P.core_y + 110;
	SDL_Rect clip = { P.core_x, P.core_y, 240, 160 };
	gfx_clip(&clip);
	int fly = t < 9 ? 9 - t : t > 44 ? t - 44 : 0;
	hammer(x, y, d < 0, t - 5, fly * fly);
	pulse(x, y - 18, t - 6);
	int wave = t - (HAMMER_HIT - 6);
	if (wave >= 0 && wave < 14) {
		Sprite *s = sprite_get(SPR_EFFECT, 8);
		int n = sprite_frame_count(s, 0);
		if (n) sprite_draw_frame(s, 0, wave % n, x + d * (30 + wave * 7), y, d < 0, 0, 0);
	}
	cafe_burst(x + 78 * d, y - 10, t - HAMMER_HIT, false);
	gfx_clip(NULL);
}

/* A short amber link. The eight directional jack-out animations are
 * present even though GutsMan's walking slots hold one pose apiece. */
static void glint(int x, int y, int r) {
	fill_rect(x - r, y - 1, r * 2 + 1, 3, rgba(252, 121, 24, 235));
	fill_rect(x - 1, y - r, 3, r * 2 + 1, rgba(255, 202, 44, 250));
	fill_rect(x - r + 1, y, r * 2 - 1, 1, WHITE);
	fill_rect(x, y - r + 1, 1, r * 2 - 1, WHITE);
}

/* The same little burst opens from the centre or closes onto it.
 * The white core stays one pixel wide at native scale. */
static void pulse(int x, int y, int t) {
	static const int dx[] = { 0, 3, 4, 3, 0, -3, -4, -3 };
	static const int dy[] = { -4, -3, 0, 3, 4, 3, 0, -3 };
	if (t < 0 || t > 11) return;
	for (int i = 0; i < 8; ++i) {
		int u = x + dx[i] * (t + 1) / 2, v = y + dy[i] * (t + 1) / 2;
		fill_rect(u - 1, v - 1, 3, 3, rgba(255, 171, 33, 248 - t * 19));
		fill_rect(u, v, 1, 1, WHITE);
	}
	if (t < 7) glint(x, y, 7 - t);
}

/* Gregar's standing poses start at zero, jack-in at 25 and
 * jack-out at 33. At the end of the flash only the beam remains. */
void patrol_beam_draw(int who, int pose, int x, int y, int t, bool arriving) {
	if (t < 0) { cafe_actor(who, pose, 0, x, y, 0); return; }
	if (t > 19) return;
	Sprite *body = sprite_get(SPR_NPC, who);
	if (t < 9 && body) {
		int anim = pose + (arriving ? 25 : 33);
		int frame = t < 4 ? 0 : 1;
		if (arriving) frame = 2 - frame;
		if (sprite_frame_count(body, anim) <= frame) { anim = pose; frame = 0; }
		sprite_draw_frame(body, anim, frame, x, y, false, t >= 5 ? SPRITE_WHITE : people_field_palette(who), FX_NO_SHADOW);
	}
	int r = t < 8 ? t + 1 : (20 - t) / 2;
	if (r) {
		fill_rect(x - r, y - 30 + t, 2 * r + 1, 34 - t, rgba(255, 168, 32, 113));
		fill_rect(x - r / 2, y - 34 + t, 2 * (r / 2) + 1, 36 - t, rgba(255, 242, 122, 200));
		fill_rect(x, y - 37 + t, 1, 39 - t, WHITE);
	}
	pulse(x, y - 14, t - 5);
}

static void link_arc(int from_x, int from_y, int to_x, int to_y, int t) {
	for (int i = 5; i >= 0; --i) {
		int k = t - i * 2;
		if (k < 0 || k > 18) continue;
		int x = from_x + (to_x - from_x) * k / 18;
		int y = from_y + (to_y - from_y) * k / 18 - k * (18 - k) / 4;
		if (!i) glint(x, y, 5);
		else {
			int r = 1 + (5 - i) / 2;
			fill_rect(x - r, y - r, r * 2, r * 2, rgba(255, 125 + 19 * (5 - i), 23, 255 - i * 29));
			fill_rect(x, y, 1, 1, WHITE);
		}
	}
	pulse(to_x, to_y, t - 18);
}

static int hop(int t) { return t > 0 && t < 18 ? t * (18 - t) / 10 : 0; }

/* The story has moved on already when they beam out at a talk's end. */
static bool met_before(const Patrol *p) {
	return friendship.project[p->who] >= (p->scene == SIGN_OFF ? DUTY_REUNION : DUTY_CHOICE);
}

/* MegaMan's reply in the first story, which their second one goes by */
static bool other_way(const Patrol *p) { return met_before(p) && (friendship.project[p->who] - DUTY_CHOICE) % 2; }

/* The clock of what they do, held where it was once they leave */
static int at_work(const Patrol *p) { return p->tick - (p->scene == SIGN_OFF ? p->age : 0); }

static void person(const Patrol *p, int slot, int face, int pose, int x, int y, int jump) {
	patrol_floor_row(p->at[slot].y);
	if (p->scene != SIGN_OFF) cafe_actor(face, pose, p->tick, x, y, jump);
	else patrol_beam_draw(face, pose & 7, x, y, p->age - (slot == LEAD ? 10 : 1), false);
}

/* Their things go along in a burst of their own. */
static bool taken(const Patrol *p) { return p->scene == SIGN_OFF && p->age > 8; }
static void burst(const Patrol *p, int x, int y) { if (p->scene == SIGN_OFF) pulse(x, y, p->age - 4); }

/* Whoever helps pulls something out from behind their back, holds it up
 * and tosses it into the open pack between the two of them. */
static void packing(const Patrol *p, int u, int v, int face) {
	enum { UP = 16, TOSS = 40, IN = 62, FLIGHT = IN - TOSS, LANDED = IN + 6 };
	bool back = met_before(p), note = other_way(p), gone = taken(p);
	int side = p->sign, t = at_work(p) % 120, px = u + side * 13, py = v + 5;
	int kind = back ? note ? SUPPLY_NOTE : SUPPLY_CAKE : SUPPLY_LAMP + at_work(p) / 120 % 3;
	int hx = u + side * 24, hy = v - 6, top = hy - (back ? 38 : 32), hand = hy - 10, fly = t - TOSS;
	patrol_floor_row(p->at[GUEST].y);
	if (t < TOSS && !gone) prop_supply(kind, hx, t < UP ? hand + (top - hand) * t / UP : top, hy);
	person(p, GUEST, back ? FACE_TECH : FACE_PROG, side > 0 ? 5 : 3, hx, hy, hop(t - TOSS + 6));
	person(p, LEAD, friend_face(p->who), face, u, v, 0);
	patrol_floor_row(p->at[LEAD].y + 5);
	if (!gone) {
		int dip = t >= IN && t < LANDED, in = py + 4;
		cafe_blob(px, py);
		prop_pack_back(px, py + dip);
		if (fly >= 0 && fly <= FLIGHT)
			prop_supply(kind, hx + (px - hx) * fly / FLIGHT, top + (in - top) * fly / FLIGHT - fly * (FLIGHT - fly) / 7, py - 2);
		prop_pack_front(px, py + dip, note);
	}
	burst(p, px, py - 8);
}

/* BN6's own "!!" beside somebody's head */
static void alarmed(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_BURST);
	if (t / 3 < sprite_frame_count(s, 0)) sprite_draw_frame(s, 0, t / 3, x, y, false, 0, FX_NO_SHADOW | FX_HALF);
}

/* How far the Navi who hides behind Mick's has stepped out. A shoulder
 * always shows. */
static int peek(int t, int *way) {
	enum { WAIT = 140, STEP = 12, LOOK = 60 };
	int k = t % 240 - WAIT, back = k - STEP - LOOK;
	*way = k > 0 && k < STEP ? 1 : back > 0 && back < STEP ? -1 : 0;
	return SDL_max(0, back > 0 ? STEP - back : SDL_min(k, STEP));
}

/* Later he looks away himself for the next one, or he jumps out at
 * MegaMan. Whoever a search got out has his place then, and looks at him. */
static void hiding(const Patrol *p, int u, int v, int face) {
	enum { BEHIND = 6, OUT = 12, BOO = 160 };   /* (about when his friend has finished saying nothing) */
	int side = p->sign, t = at_work(p), out = 0, way = 0, pose = 4, jump = 0, fright = -1, guest = duty_guest(p);
	if (guest) {
		out = OUT;
		pose = p->at[LEAD].x < p->me.x ? 3 : 5;
	} else if (other_way(p)) {
		int k = p->scene == DUTY_CHAT ? p->age - BOO : p->scene == SIGN_OFF ? 18 : 0;
		out = OUT * SDL_min(SDL_max(k, 0), 18) / 18;
		jump = hop(k);
		fright = p->scene == DUTY_CHAT ? k - 6 : -1;
	} else if (met_before(p)) {
		out = OUT;
		face = side > 0 ? 7 : 0;
		if (t % 200 >= 26) pose = side > 0 ? 0 : 7;
	} else {
		out = peek(t, &way);
		if (way) pose = 8 + (way * side > 0 ? 3 : 5);
	}
	person(p, GUEST, guest ? guest : FACE_NAVI, pose, u + side * (BEHIND + out), v - 6, jump);
	person(p, LEAD, friend_face(p->who), face, u, v, hop(fright));
	if (fright >= 0) alarmed(u - 14 * side, v - 40, fright);
}

/* One arrow at a time. Glide walks nowhere, he looks back and forth. */
static void signing(const Patrol *p, int u, int v, int face) {
	int x = u + p->sign * 24, y = v - (other_way(p) ? 2 : 6);
	patrol_floor_row(p->at[GUEST].y);
	if (!taken(p)) prop_signpost(x, y, met_before(p), p->sign);
	burst(p, x, y - 16);
	person(p, LEAD, friend_face(p->who), face, u, v, 0);
}

/* Roll's caller can echo her tune. */
static void humming(const Patrol *p, int u, int v, int face) {
	int t = p->tick % 120, beat = t % 60, way = t < 60 ? p->sign : -p->sign;
	if (p->scene != SIGN_OFF && (t < 48 || (other_way(p) && t >= 60 && t < 108)))
		cafe_heart(u + way * (9 + beat / 7), v - 26 - beat / 3);
	person(p, LEAD, friend_face(p->who), face, u, v, 0);
}

/* They look at their work, or at MegaMan while he is there. Mick's Navi
 * makes a point of looking the other way. */
void patrol_work_draw(const Patrol *p, int x, int y, bool chat) {
	int u = x + p->at[LEAD].x, v = y + p->at[LEAD].y, face = p->at[LEAD].x < p->me.x ? 3 : 5, work = p->sign > 0 ? 3 : 5;
	bool busy = chat || p->near || p->scene == MISSION || p->scene == SIGN_OFF;
	if (!busy && p->who != FRIEND_ROLL)
		face = p->who == FRIEND_MICK || (p->who == FRIEND_GLIDE && p->tick % 120 < 45) ? 8 - work : work;
	switch (p->who) {
	case FRIEND_MICK: hiding(p, u, v, face); break;
	case FRIEND_TAB: packing(p, u, v, face); break;
	case FRIEND_GLIDE: signing(p, u, v, face); break;
	default: humming(p, u, v, face);
	}
	if (!chat && p->near) cafe_key(u, v - (p->who == FRIEND_MICK ? 49 : 42), true);
}

/* Between two of MegaMan's visits they look around. */
static bool idle(const Patrol *p) { return !p->near && (p->scene == WAITING || p->scene == ESCORT); }

/* The lost Navi looks from one virus to the other with his back to the
 * void, and jumps for joy when they are gone. */
static void guest(const Patrol *p, int u, int v) {
	int who = patrol_passenger_face(p->story), toward = p->at[GUEST].x < p->me.x ? 3 : 5;
	if (p->scene == LEAVING) { patrol_beam_draw(who, toward, u, v, p->age - 1, false); return; }
	if (p->people > VIRUS) {
		int t = p->tick % 150, other = p->at[p->tick / 40 % 2 ? VIRUS : VIRUS + 1].x;
		cafe_actor(who, other < p->at[GUEST].x ? 5 : other > p->at[GUEST].x ? 3 : 4, p->tick, u + (p->tick / 3 & 1), v, 0);
		alarmed(u + 14, v - 22, t);
		return;
	}
	int jump = p->scene == COUNTING && p->age < 16 ? p->age * (16 - p->age) / 8 : p->scene == FREED ? hop(p->age % 21) : 0;
	cafe_actor(who, idle(p) && p->tick % 120 < 32 ? 4 : toward, p->tick, u, v, jump);
}

static void lead(const Patrol *p, int u, int v) {
	int face = p->at[LEAD].x < p->me.x ? 3 : 5;
	if (p->scene == LEAVING) patrol_beam_draw(FACE_GUTS, 8 - face, u, v, p->age - 25, false);
	else if (p->scene == ARRIVING) patrol_beam_draw(FACE_GUTS, face, u, v, 32 - p->age, true);
	else if (p->scene == LINKING || (p->scene == JOINING && p->age)) patrol_beam_draw(FACE_GUTS, face, u, v, p->age, false);
	else if (p->scene != BATTLE && p->scene != EXERCISE)
		cafe_actor(FACE_GUTS, idle(p) && p->tick % 120 < 42 ? 8 - face : face, p->tick, u, v, 0);
}

/* A virus watches the Navi it has cornered until MegaMan comes for it. */
static void prowler(const Patrol *p, int k, int u, int v) {
	int at = p->at[VIRUS + k].x;
	bool turned = p->scene == LINKING || p->scene == BATTLE;
	int prey = turned ? p->me.x : p->at[GUEST].x;
	const DenMotion *m = &p->virus[k];
	bool left = prey < at || (prey == at && !k);
	patrol_floor_under(m->body.spr, m->body.anim, m->body.frame, left, den_motion_fx(m), (SDL_Point){ u, v }, m->lift);
	den_motion_draw(m, u, v - m->lift, left, virus_palette(m->ai, p->form[k]));
}

/* From the back of the picture to the front, MegaMan among them. */
static void line_up(const Patrol *p, int x, int y, bool chat) {
	int order[PATROL_MOST];
	for (int i = 0; i < p->people; ++i) {
		int j = i;
		for (; j > 0 && p->at[order[j - 1]].y > p->at[i].y; --j) order[j] = order[j - 1];
		order[j] = i;
	}
	for (int k = 0; k < p->people; ++k) {
		int i = order[k], u = x + p->at[i].x, v = y + p->at[i].y;
		patrol_floor_row(p->at[i].y);
		if (i == LEAD) lead(p, u, v);
		else if (i == GUEST) guest(p, u, v);
		else prowler(p, i - VIRUS, u, v);
	}
	patrol_floor_close();
	int u = x + p->at[LEAD].x, v = y + p->at[LEAD].y - 14, mx = x + p->me.x, my = y + p->me.y - 17;
	if (p->scene == ARRIVING) link_arc(mx, my, u, v, p->age - 2);
	else if (p->scene == LINKING || (p->scene == JOINING && p->age)) link_arc(u, v, mx, my, p->age - 7);
	if (!chat && p->near) cafe_key(x + p->at[p->close].x, y + p->at[p->close].y - 42, true);
	/* The virus under the question's cursor, by that same green arrow. */
	if (p->aim >= 0 && VIRUS + p->aim < p->people)
		look_vertical_arrow(x + p->at[VIRUS + p->aim].x - LOOK_ARROW_W / 2, y + p->at[VIRUS + p->aim].y - 38 + p->tick / 8 % 3, true);
}

static bool in_view(const Patrol *p) {
	for (int i = 0; i < p->people; ++i)
		if (p->at[i].x > -40 && p->at[i].x < 280 && p->at[i].y >= 0 && p->at[i].y < 210) return true;
	return false;
}

void patrol_crew_draw(const Patrol *p) {
	if (!p->job && !in_view(p)) return;
	bool chat = director_cover() == COVER_CHAT;
	int x = P.core_x, y = P.core_y;
	SDL_Rect clip = { x, y, 240, chat ? 99 : 160 };
	gfx_clip(&clip);
	patrol_floor_open();
	if (p->who < 0) line_up(p, x, y, chat);
	else if (!duty_draw(p, x, y, chat) && in_view(p)) patrol_work_draw(p, x, y, chat);
	patrol_floor_close();
	gfx_clip(NULL);
}
