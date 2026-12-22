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
#include "pet_look.h"
#include "platform.h"
#include "text.h"

static void pulse(int x, int y, int t);

static void hammer(int x, int y, bool left, int t) {
	Sprite *s = cafe_gutsman();
	if (!s) return;
	bool swing = t >= 0 && t < 35;
	int frame = t < 6 ? 0 : t < 12 ? 1 : t < 16 ? 2 : t < 20 ? 3 : t < 26 ? 4 : 5;
	sprite_draw_frame(s, swing ? 6 : 0, swing ? frame : 0, x, y, left, 0, 0);
}

void patrol_hammer_draw(const Patrol *p) {
	int t = p->swing, d = p->hammer;
	int x = P.core_x + 120 + 20 * d, y = P.core_y + 110;
	SDL_Rect clip = { P.core_x, P.core_y, 240, 160 };
	gfx_clip(&clip);
	int fly = t < 9 ? 9 - t : t > 44 ? t - 44 : 0;
	hammer(x, y - fly * fly, d < 0, t - 5);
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
		sprite_draw_frame(body, anim, frame, x, y, false, t >= 5 ? SPRITE_WHITE : cafe_field_palette(who), FX_NO_SHADOW);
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

/* A pair of contradictory signs. On the way back Glide has turned
 * the lower one around. Keep the arrows on their post. */
static void signpost(int x, int y, bool fixed, int side) {
	fill_rect(x - 2, y - 25, 4, 25, LOOK_EXIT);
	fill_rect(x - 1, y - 24, 2, 23, LOOK_METAL_HI);
	for (int i = 0; i < 2; ++i) {
		int u = x + (i ? -2 : 2), v = y - 26 + 11 * i;
		look_tag(u - 8, v, 16, 11, "", LOOK_NAVY_LO);
		look_arrow(u - 4, v + 1, (fixed || !i) == (side < 0));
	}
}

static void delivery(int x, int y, int t) {
	/* A little version of the enamel cup at the cafe hatch. */
	fill_rect(x + 3, y + 2, 4, 5, LOOK_EXIT);
	fill_rect(x + 3, y + 3, 3, 2, LOOK_PAGE);
	fill_rect(x - 5, y + 1, 10, 6, LOOK_EXIT);
	fill_rect(x - 4, y, 8, 8, LOOK_EXIT);
	fill_rect(x - 4, y + 2, 8, 4, LOOK_EDGE_HI);
	fill_rect(x - 3, y + 1, 6, 6, LOOK_PAGE);
	fill_rect(x - 3, y + 2, 6, 1, rgba(135, 67, 40, 255));
	fill_rect(x - 1, y + 4, 2, 2, LOOK_ORANGE);
	for (int i = 0; i < 2; ++i) {
		int k = (t / 3 + i * 5) % 10;
		fill_rect(x - 2 + i * 3 + k / 3 % 2, y - 2 - k, 1, 2, rgba(255, 246, 209, 250 - k * 20));
	}
}

/* The regular passes over the cup. After the new hire the two
 * clerks each have one. On a break the cup changes hands instead. */
static void cups(int x, int y, int side, int t, bool back, bool second) {
	if (back && !second) {
		delivery(x + side * 5, y - 12, t);
		delivery(x + side * 21, y - 16, t + 14);
		return;
	}
	int pass = t < 42 ? 0 : t < 62 ? (t - 42) / 2 : 10;
	if (second) pass = 10 - pass;
	delivery(x + side * (17 - pass), y - 14 + pass / 3, t);
}

static int hop(int t) { return t > 0 && t < 18 ? t * (18 - t) / 10 : 0; }

/* The pupil copies the teacher, then teaches the move or plays
 * the virus alongside him. Roll's caller can echo her tune. */
static void work(const Patrol *p, int u, int v, int face, bool busy) {
	int who = p->who, side = p->sign, t = p->tick % 120, other = u + side * 24;
	int stage = friendship.project[who];
	bool back = stage >= DUTY_CHOICE, second = back && (stage - DUTY_CHOICE) % 2;
	int across = side > 0 ? 3 : 5, jump = 0;
	if (!busy && who != FRIEND_ROLL) face = across;
	if (p->people > 1) patrol_floor_row(p->at[GUEST].y);
	if (who == FRIEND_MICK || who == FRIEND_TAB) {
		bool lesson = who == FRIEND_MICK;
		if (lesson) jump = hop(t - (second ? 21 : 0));
		int pupil = lesson ? hop(t - (back ? 0 : 21)) : 0;
		cafe_actor(FACE_PROG, 8 - across, p->tick, other, v - 6, pupil);
	} else if (who == FRIEND_GLIDE) {
		signpost(other, v - (second ? 2 : 6), back, side);
		if (t < 45 && !busy) face = 8 - across;
	} else if (t < 48 || (second && t >= 60 && t < 108)) {
		int beat = t % 60;
		cafe_heart(u + (t < 60 ? side : -side) * (9 + beat / 7), v - 26 - beat / 3);
	}
	patrol_floor_row(p->at[LEAD].y);
	cafe_actor(friend_face(who), face, p->tick, u, v, jump);
	if (who == FRIEND_TAB) cups(u, v, side, t, back, second);
}

void patrol_work_draw(const Patrol *p, int x, int y, bool chat) {
	int side = p->sign, u = x + p->at[LEAD].x, v = y + p->at[LEAD].y;
	int face = p->at[LEAD].x < p->me.x ? 3 : 5;
	if (p->scene == SIGN_OFF) {
		if (p->people > 1) patrol_floor_row(p->at[GUEST].y);
		if (p->who == FRIEND_MICK || p->who == FRIEND_TAB)
			patrol_beam_draw(FACE_PROG, side > 0 ? 5 : 3, u + side * 24, v - 6, p->age - 1, false);
		patrol_floor_row(p->at[LEAD].y);
		patrol_beam_draw(friend_face(p->who), face, u, v, p->age - 10, false);
		return;
	}
	work(p, u, v, face, chat || p->near);
	if (!chat && p->near) cafe_key(u, v - (p->who == FRIEND_MICK ? 49 : 42), true);
}

/* BN6's own "!!" beside somebody's head, now and then. */
static void alarmed(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_BURST);
	if (t / 3 < sprite_frame_count(s, 0)) sprite_draw_frame(s, 0, t / 3, x, y, false, 0, FX_NO_SHADOW | FX_HALF);
}

/* Between two of MegaMan's visits they look around. */
static bool idle(const Patrol *p) { return !p->near && (p->scene == WAITING || p->scene == ESCORT); }

/* The lost Navi looks from one virus to the other with his back to the
 * void, and jumps for joy when they are gone. */
static void guest(const Patrol *p, int u, int v) {
	int who = p->who < 0 && p->rescue ? patrol_passenger_face(p->story) : FACE_NAVI;
	int toward = p->at[GUEST].x < p->me.x ? 3 : 5;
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
	cafe_blob(u, v);
	den_motion_draw(&p->virus[k], u, v - p->virus[k].lift, prey < at || (prey == at && !k), virus_palette(p->virus[k].ai, p->form[k]));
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
