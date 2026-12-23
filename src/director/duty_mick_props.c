/* What stands in the corner, BN6's own map objects, and what each of the
 * twelve has with them (duty_mick_draw.h). */
#include "duty_mick_draw.h"

#include <stdlib.h>
#include <string.h>

#include "cafe_game.h"
#include "chatbox.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"

/* BN6's objects (sprite list 7) that are about as big as a Navi. How tall
 * they are is part of the rules (duty_mick_room.c), the tallest five first. */
static const struct { uint8_t sprite, half; int8_t down; } things[MICK_SPOTS] = {
	{ 0x0C, 23, 0 },    /* a steel crate */
	{ 0x2B, 15, -4 },   /* a cup that says WELCOME */
	{ 0x5C, 15, 0 },    /* a computer */
	{ 0x7F, 18, 0 },    /* a teddy bear */
	{ 0x7E, 20, 0 },    /* a shogi piece */
	{ 0x1B, 16, 0 },    /* a blue chest */
	{ 0x3D, 16, 0 },    /* a capsule */
	{ 0x80, 19, 0 },    /* a rubber duck */
	{ 0x75, 14, 0 },    /* a little robot */
};
enum { PARCEL = 0x1B, STOOL = 0x5E, PARCEL_TOP = 25 };

int mick_thing_half(int thing) { return things[thing].half; }

static void object(int sprite, int x, int y, int tick) {
	Sprite *s = sprite_get(SPR_OBJECT, sprite);
	int n = s ? sprite_frame_count(s, 0) : 0;
	if (n) sprite_draw_frame(s, 0, tick / 12 % n, x, y, false, 0, 0);
}

/* It shakes with whoever can't sit still behind it. */
void mick_thing(const MickRoom *m, int spot, int x, int y) {
	int thing = m->spot[spot].thing, shake = 0;
	for (int i = 0; i < m->people; ++i) {
		const MickShy *s = &m->shy[i];
		if (s->doing != SHY_HIDING || s->spot != spot || !s->left) continue;
		if (s->clue == CLUE_WOBBLE || (s->clue == CLUE_SNEEZE && s->left > 46)) shake = s->left / 3 % 2 ? 1 : -1;
	}
	object(things[thing].sprite, x + shake, y + things[thing].down, m->tick);
}

/* ---- a shadow three times a HeelNavi's size ---- */

enum { TALL_W = 84, TALL_H = 120, TALL_FOOT = 102, TIMES = 3 };
static struct { SDL_Texture *texture; int lost; bool tried; } H;

void mick_props_shut(void) {
	if (H.texture && H.lost == P.textures_lost) SDL_DestroyTexture(H.texture);
	H = (__typeof__(H)){ 0 };
}

static void shadow_make(int face) {
	static uint32_t px[TALL_W * TALL_H];
	H.tried = true;
	H.lost = P.textures_lost;
	memset(px, 0, sizeof px);
	gfx_clip(NULL);   /* (the wipe's holds in memory, too) */
	gfx_draw_into(px, TALL_W, TALL_H, TALL_W * 4);
	sprite_draw_into(sprite_get(SPR_NPC, face), 4, 0, TALL_W / 2, TALL_FOOT, 0, TIMES);
	gfx_draw_into(NULL, 0, 0, 0);
	cafe_clip(NULL);
	for (int i = 0; i < TALL_W * TALL_H; ++i) if (px[i]) px[i] = 0xFFFFFFFFu;
	H.texture = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, TALL_W, TALL_H);
	if (!H.texture) return;
	SDL_UpdateTexture(H.texture, NULL, px, TALL_W * 4);
	SDL_SetTextureBlendMode(H.texture, SDL_BLENDMODE_BLEND);
}

/* How tall it stands behind him: up at once, and smaller with his breath */
static int looming(const MickRoom *m, const MickShy *s) {
	if (s->doing != SHY_HIDING || !s->timer || m->over) return 0;
	int up = SDL_min(s->timer, 12) * TALL_H / 12;
	return s->timer > 190 ? up * (240 - s->timer) / 60 : up;
}

static void giant(const MickRoom *m, const MickShy *s, int x, int y) {
	int h = looming(m, s);
	if (H.tried && H.lost != P.textures_lost) mick_props_shut();
	if (!H.tried) shadow_make(mick_face(m, s));
	if (h <= 0 || !H.texture) return;
	SDL_Rect dst = { x - TALL_W * h / TALL_H / 2, y - h * TALL_FOOT / TALL_H, TALL_W * h / TALL_H, h };
	/* (a rim, or it would be black on black) */
	SDL_SetTextureColorMod(H.texture, 176, 112, 255);
	for (int k = 0; k < 4; ++k) {
		SDL_Rect rim = { dst.x + (k % 2 ? 0 : k - 1), dst.y + (k % 2 ? k - 2 : 0), dst.w, dst.h };
		SDL_RenderCopy(P.renderer, H.texture, NULL, &rim);
	}
	SDL_SetTextureColorMod(H.texture, 16, 4, 40);
	SDL_RenderCopy(P.renderer, H.texture, NULL, &dst);
}

/* Two slanted eyes up there */
static void glare(const MickRoom *m, const MickShy *s, int x, int y) {
	int h = looming(m, s), v = y - h * 76 / TALL_H;
	if (h < TALL_H / 2) return;
	for (int i = -1; i <= 1; i += 2)
		for (int k = 0; k < 9; ++k) {
			int top = k / 2;
			fill_rect(x + i * (4 + k), v - top, 1, 5 - abs(4 - k) / 2, m->tick / 4 % 8 ? LOOK_ORANGE : LOOK_GOLD);
		}
}

/* ---- the other eleven ---- */

/* NOBODY HERE, and an arrow at him. Or what the one who only wanted to
 * sit down sits on. */
void mick_sign(const MickRoom *m, int x, int y) {
	const MickShy *s = &m->shy[MICK_WANTED - 1];
	int w = look_caps_width("NOBODY") + 7, u = x + m->sign.x, v = y + m->sign.y - m->lift;
	if (m->tonight == WAY_SEAT) { object(STOOL, u, v, 0); return; }
	fill_rect(u - 2, v - 8, 4, 9, LOOK_EXIT);
	fill_rect(u - 1, v - 8, 2, 8, LOOK_METAL);
	fill_rect(u - w / 2 - 1, v - 29, w + 2, 22, LOOK_EXIT);
	fill_rect(u - w / 2, v - 28, w, 20, LOOK_PANEL_GOLD);
	fill_rect(u - w / 2, v - 9, w, 1, LOOK_ORANGE);
	look_caps(u - w / 2 + 4, v - 26, "NOBODY", LOOK_EXIT, rgba(0, 0, 0, 0));
	int here = look_caps_width("HERE");
	bool right = s->doing == SHY_RUNNING && !m->lift ? s->x / MICK_PX > m->sign.x : s->side < 0;
	look_caps(right ? u - w / 2 + 4 : u + w / 2 - 3 - here, v - 16, "HERE", LOOK_EXIT, rgba(0, 0, 0, 0));
	look_arrow(right ? u + w / 2 - 10 : u - w / 2 + 2, v - 18, right);
}

void mick_box(int x, int y) { object(PARCEL, x, y, 0); }

/* A chest with a big bow. The ribbon's ends swing as he goes. */
static void parcel(int x, int y, int tick) {
	static const char *const bow[] = {
		"...####.........####...",
		".##gggo##.....##ogggo#.",
		"#ggooooooo#.#ooooooogg#",
		"#goooooooo###ooooooooo#",
		"#ooooo###ogggo###ooooo#",
		"#ooo##..#ggooo#..##ooo#",
		".###...##ooooo##...###.",
		"......#oo#ooo#oo#......",
		".....#oo#.###.#oo#.....",
		"....#oo#.......#oo#....",
		"....####.......####....",
	};
	object(PARCEL, x, y, tick);
	for (int v = 0; v < (int)(sizeof bow / sizeof *bow); ++v)
		for (int u = 0, n; bow[v][u]; u += n) {
			char c = bow[v][u];
			for (n = 1; bow[v][u + n] == c; ) ++n;
			int swing = v > 7 && tick / 12 % 2;
			if (c != '.') fill_rect(x - 11 + u + swing, y - PARCEL_TOP - 5 + v, n, 1, c == '#' ? LOOK_EXIT : c == 'g' ? LOOK_PANEL_GOLD : LOOK_ORANGE);
		}
}

/* As he holds it: before his face, or a bit lower to see over it. Folded
 * up once he knows where he is. */
static void chart(int x, int y, bool look, int fold) {
	int v = y - (look ? 21 : 32), half = 12 - 4 * fold;
	if (half <= 0) return;
	fill_rect(x - half - 1, v - 1, 2 * half + 2, 18, LOOK_EXIT);
	fill_rect(x - half, v, 2 * half, 16, LOOK_PAGE);
	if (fold) return;
	fill_rect(x - 4, v, 1, 16, LOOK_INK_SHADE);
	fill_rect(x + 4, v, 1, 16, LOOK_INK_SHADE);
	for (int i = 0; i < 7; ++i) fill_rect(x - 9 + 2 * i, v + 11 - (i > 2 ? 3 : 0) - (i > 4 ? 4 : 0), 1, 1, LOOK_GREEN_LO);
	fill_rect(x + 5, v + 3, 3, 3, LOOK_NEW_SHADE);
}

/* His flag, for the group that isn't there */
static void pennant(const MickRoom *m, int x, int y) {
	int wave = m->tick / 10 % 2;
	fill_rect(x - 1, y - 15, 3, 16, LOOK_EXIT);
	fill_rect(x, y - 14, 1, 14, LOOK_METAL_HI);
	for (int k = 0; k < 4; ++k) fill_rect(x + 1 + 2 * k, y - 14 + k / 2 + (k > 1 ? wave : 0), 2, 7 - 2 * (k / 2) - k % 2, LOOK_NEW);
}

void mick_prop_behind(const MickRoom *m, const MickShy *s, int x, int y) {
	if (s->way == WAY_HEEL) giant(m, s, x, y);
}

void mick_prop_before(const MickRoom *m, const MickShy *s, int x, int y) {
	int safe = s->doing == SHY_SAFE ? s->age : 0;
	if (s->way == WAY_PRESENT && s->doing <= SHY_SAFE && safe < MICK_UNPACK) parcel(x, y - 8 - SDL_min(2 * safe, 26), m->tick);
	if (s->way == WAY_MAP && s->doing <= SHY_SAFE) chart(x, y, s->doing >= SHY_COMING || s->clue == CLUE_EYES, safe / 3);
	if (s->way == WAY_GUIDE && s->doing >= SHY_COMING) pennant(m, x + 9, y - 21);
}

static void note(int x, int y) {
	fill_rect(x - 1, y - 7, 5, 4, LOOK_EXIT);
	fill_rect(x - 1, y - 7, 3, 9, LOOK_EXIT);
	fill_rect(x - 4, y - 2, 6, 5, LOOK_EXIT);
	fill_rect(x, y - 6, 1, 7, LOOK_PANEL_GOLD);
	fill_rect(x + 1, y - 6, 2, 2, LOOK_PANEL_GOLD);
	fill_rect(x - 3, y - 1, 4, 3, LOOK_PANEL_GOLD);
}

/* She can be heard before she can be seen: from her side of the light, and
 * more of it the nearer */
static void humming(const MickRoom *m, const MickShy *s, int x, int y) {
	int lx = m->x / MICK_PX, ly = m->y / MICK_PX, u = s->x / MICK_PX, v = s->y / MICK_PX - 30, d = mick_gap(s);
	if (d > MICK_FAR) { u = lx + (u - lx) * 44 / d; v = ly + (v - ly) * 44 / d; }
	for (int k = 0; k < s->count; ++k) {
		int t = (m->tick + 90 * k / s->count) % 90;
		if (t < 70) note(x + u + 8 * k - 4 * s->count + (t / 14 % 2 ? 1 : -1), y + SDL_max(v - 4 * s->count - t / 6, 18));
	}
}

static void snoring(const MickRoom *m, int x, int y) {
	for (int k = 0; k < 3; ++k) {
		int t = (m->tick + 32 * k) % 96;
		if (t < 80) cafe_caption(x + 6 + t / 6, y - t / 4, "Z", false);
	}
}

void mick_prop_over(const MickRoom *m, const MickShy *s, int x, int y) {
	if (s->doing != SHY_HIDING || m->over) return;
	int top = s->spot < MICK_SPOTS ? y + 9 - mick_thing_top(m->spot[s->spot].thing) : y - 36;
	switch (s->way) {
	case WAY_ASLEEP: if (s->nerve < MICK_LOOK) snoring(m, x + 4, top - 6); break;
	case WAY_SINGER: if (s->clue == CLUE_CALL) humming(m, s, x - s->x / MICK_PX, y - s->y / MICK_PX); break;
	case WAY_GUIDE: if (s->count || (m->say == SAY_CALL && m->who == (int)(s - m->shy))) pennant(m, x + mick_thing_half(m->spot[s->spot].thing) - 2, top + 9); break;
	case WAY_HEEL: glare(m, s, x, y); break;
	case WAY_PHOTO:
		if (m->flash < 14) break;
		fill_rect(x - 12, top - 5, 25, 3, LOOK_PAGE);
		fill_rect(x - 1, top - 16, 3, 25, LOOK_PAGE);
		fill_rect(x - 5, top - 8, 11, 9, LOOK_TEXT);
		break;
	default: break;
	}
}

/* BN6's six colours, NaviShape.color */
static void cell(int color, int x, int y, int size) {
	static const SDL_Color face[] = { { 206, 206, 214, 255 }, { 255, 255, 255, 255 }, { 239, 247, 0, 255 }, { 255, 148, 231, 255 },
		{ 231, 0, 0, 255 }, { 16, 99, 255, 255 }, { 0, 239, 16, 255 } };
	SDL_Color c = face[color >= 1 && color <= 6 ? color : 0], shade = { c.r * 3 / 4, c.g * 3 / 4, c.b * 3 / 4, 255 };
	fill_rect(x, y, size, size, shade);
	fill_rect(x, y, size - 1, size - 1, c);
}

void mick_program(int i, int x, int y) {
	enum { CELL = 4 };
	NaviShape s;
	int l = 7, t = 7, r = -1, b = -1;
	if (!mick_prize(i, &s)) return;
	for (int v = 0; v < 7; ++v)
		for (int u = 0; u < 7; ++u) {
			if (!s.cell[v][u]) continue;
			l = SDL_min(l, u); r = SDL_max(r, u); t = SDL_min(t, v); b = SDL_max(b, v);
		}
	if (r < 0) return;
	x -= (r - l + 1) * CELL / 2;
	y -= (b - t + 1) * CELL;
	for (int pass = 0; pass < 2; ++pass)
		for (int v = t; v <= b; ++v)
			for (int u = l; u <= r; ++u) {
				if (!s.cell[v][u]) continue;
				int px = x + (u - l) * CELL, py = y + (v - t) * CELL;
				if (pass) cell(s.color, px, py, CELL);
				else fill_rect(px - 1, py - 1, CELL + 2, CELL + 2, LOOK_EXIT);
			}
}

/* Not across anybody's eyes: over them, or below at the top of the picture */
static int beside_eyes(const MickRoom *m, int u, int v, int half) {
	for (int i = 0; i < m->people; ++i) {
		const MickPoint e = mick_look_from(m, &m->shy[i]);
		if (i == m->who || m->shy[i].doing != SHY_HIDING || SDL_abs(e.x - u) > half + 6 || v < e.y - 10 || v > e.y + 5) continue;
		v = e.y > 18 ? e.y - 12 : e.y + 7;
	}
	return v;
}

/* Out loud, in the chat box's own letters: a tail down to whoever says it
 * at `who`, or to the left where that is -1 */
static void aloud(const char *s, int age, int who, int l, int top) {
	enum { TALL = 18, ROOM = 7 };
	int w = chatbox_text_width(s) + 2 * ROOM, pop = age < 3 ? 3 - age : 0;
	if (who >= 0) l = SDL_max(P.core_x + 2, SDL_min(who - w / 2, P.core_x + 238 - w));
	chatbox_bubble(l, top + pop, w, TALL - 2 * pop);
	if (who < 0) chatbox_tail(l - 3, top + TALL / 2, true);
	else chatbox_tail(SDL_max(l + 3, SDL_min(who - 3, l + w - 10)), top + TALL - 1, false);
	if (!pop) chatbox_text(l + ROOM, top + 2, s, age * 3 / 2);
}

/* Mick leans into the picture, whispers, and is gone again. */
static void whisper(const char *s, int age, int left, int tick, int x, int y) {
	enum { LEAN = 7, WIDE = 48, TALL = 56 };
	int in = SDL_min(SDL_min(age, left), LEAN);
	cafe_call(FACE_MICK, x + WIDE / 2 - (LEAN - in) * WIDE / LEAN, y + TALL / 2, tick);
	if (in == LEAN) aloud(s, age - LEAN, -1, x + WIDE + 5, y + 4);
}

/* One line at a time. In the light they talk, in the dark it's a cry or a
 * whisper over whoever it comes from. */
void mick_words_draw(const MickRoom *m, int x, int y) {
	const char *s = mick_line(m);
	int age = m->tick - m->said;
	if (!s) return;
	if (m->who < 0) { whisper(s, age, mick_say_lasts(m->say) - age, m->tick, x, y); return; }
	const MickShy *t = &m->shy[m->who];
	int u = t->x / MICK_PX, v = t->y / MICK_PX - 44, half = look_caps_width(s) / 2 + 3;
	if (t->doing == SHY_SAFE || t->doing == SHY_LEAVING) v -= 9;   /* (over what they hold up) */
	if (t->doing >= SHY_SAFE) { aloud(s, age, x + u, 0, y + SDL_max(v - 14, 2)); return; }
	if (t->doing == SHY_HIDING && t->spot < MICK_SPOTS) v = m->spot[t->spot].at.y - mick_thing_top(m->spot[t->spot].thing) - 17;
	if (t->way == WAY_HEEL && t->doing == SHY_HIDING) v = m->spot[t->spot].at.y - 8;
	if (t->way == WAY_SEAT && t->doing == SHY_HIDING) v -= 13;
	if (t->way == WAY_SIGN && m->lift) v -= 14;
	u = SDL_max(half, SDL_min(u, 240 - half));
	cafe_caption(x + u, y + SDL_max(beside_eyes(m, u, v, half), 5), s, false);
}
