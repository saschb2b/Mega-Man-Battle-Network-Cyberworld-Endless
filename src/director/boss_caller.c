/* Whoever came up, at the end of the act it stands at (docs/game/unknown-caller.md,
 * The last fight). Nobody waits in the arena but a small light over its floor,
 * until MegaMan is there and the guardian's body comes down on it. The battle is
 * that guardian's, with his HP, his prize and the way on behind him: nothing of
 * the run is another for it. The light is what is left. It goes round him, has
 * its say, and goes on ahead by the exit pad. It is drawn into BN6's own picture,
 * so it goes behind MegaMan and gets the LCD's colours with the floor. */
#include "boss_stage.h"

#include <math.h>
#include <string.h>

#include "bn6_expression.h"
#include "bn6_fields.h"
#include "boss.h"
#include "call_words.h"
#include "camp.h"
#include "chat_box.h"
#include "cinema.h"
#include "director.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "guardians.h"
#include "picture_ink.h"
#include "platform.h"
#include "talk.h"

/* What follows the battle, a part at a time: what the light does for so many
 * frames, and then what is said (caller_tells_words; none in the first and last) */
enum { LEFT_THERE, ROUND_HIM, STAYS, LOOKS_UP, GOES_AHEAD, PARTS };
static const int lasts[PARTS] = { [LEFT_THERE] = 100, [ROUND_HIM] = 160, [STAYS] = 50, [LOOKS_UP] = 110, [GOES_AHEAD] = 64 };

enum { SEEPS_OUT = 16, ALONE = 42 };       /* frames of his log-out till it shows in the body, and till the body is gone */
enum { COMES_OVER = 36, IS_ROUND = 150 };  /* ... of its way to MegaMan, and till it has been round him */
enum { GOES_IN = 14, DROPS = 16 };         /* ... into the body, and into the pad */
enum { FADES_IN = 16 };                    /* ... after a card, a fade or a menu */
enum { DUSK = 118, FALLS = 70 };           /* how dark the layer gets around it when it is alone with them, and the frames it takes */

#define TURN     6.2831853f
#define OVER     14.f   /* how high over the floor it is, in the picture's pixels, */
#define CHEST    20.f   /* ... and in a body, or beside MegaMan's face */
#define RING_W   25.f   /* its way round him */
#define RING_H   8.f
#define HIGHER   10.f   /* and how far it goes up to look */

/* A place on the layer, and from there across the picture and over the floor */
typedef struct { float x, y, z, u, v, up; } Spot;

static struct {
	bool here, ahead;       /* it stands on this layer, or has gone on from it */
	int phase, t;           /* the staging's (boss_stage.h) */
	int part, since;        /* what follows the battle, and the frames in it */
	bool reads;             /* ... its words up */
	int inside, shown;      /* frames in the body, and since the picture is clear */
	int looks;              /* the eighth MegaMan was turned to last, -1 none */
	int frame;              /* the director's, */
	int clock;              /* ... and its own */
	uint16_t his[16];       /* MegaMan's colours on the net, of his look */
	/* and what the picture has of it: the light and how much of it, */
	Spot at;
	int lit;
	int dusk;               /* ... how much darker the rest is, in 256ths, */
	bool body, behind;      /* ... only its glow, in the guardian's body, or behind MegaMan */
} C;

static bool its_layer(const GuardianStage *g) {
	return camp_story_on() && camp_story_told(CAMP_STOPPED) && !camp_story_told(CAMP_DOOR) && run.side_kind == LAYER_NORMAL && !layer.dark &&
		run.biome != BIOME_NEST && run.depth == story_stands_on() && g->navi && !super_grand(g->navi) && !guardian_legend(g->navi);
}

void caller_begin(const GuardianStage *g) {
	memset(&C, 0, sizeof C);
	C.looks = -1;
	if (!its_layer(g)) return;
	C.ahead = camp_story_noted(NOTE_MET);
	C.here = !C.ahead;
	for (int i = 1; i < 16; ++i) C.his[i] = emu_read16(BN6_LOOK_FIELD_PALS + 2u * (uint32_t)i);
}

bool caller_here(void) { return C.here; }
bool caller_ahead(void) { return C.ahead; }
bool caller_face(void) { return C.here || camp_story_told(CAMP_DOOR); }

/* ---- the battle's two ends ---- */

bool caller_speak(void) {
	return talk_start(caller_meets_words(guardian(D.objs.guardian.navi)->name, camp_story_noted(NOTE_SCARED)), FACE_MEGAMAN);
}

void caller_lost(void) {
	if (C.here) camp_story_note(NOTE_SCARED);
}

static void next_part(void) {
	++C.part;
	C.since = 0;
	C.reads = false;
	cinema_input(CINEMA_HOLD);
	/* (the bars were the battle's) */
	cinema_letterbox(false);
}

bool caller_farewell(void) {
	if (C.reads) {
		++C.since;
		if (!talk_busy()) next_part();
	} else if (++C.since == ALONE && C.part == LEFT_THERE) {
		game_call_then_update(BN6_PLAY_SOUND, BN6_SOUND_TYPE, 0);
	} else if (C.since >= lasts[C.part]) {
		const char *words = C.part == LEFT_THERE || C.part == GOES_AHEAD ? NULL : caller_tells_words(C.part - ROUND_HIM, camp_story_noted(NOTE_GIFT));
		if (!words) next_part();
		else C.reads = talk_start(words, FACE_MEGAMAN);
	}
	if (C.part < PARTS) return false;
	C.here = false;
	C.ahead = true;
	camp_story_note(NOTE_MET);
	return true;
}

/* ---- where it is ---- */

/* 0 to 1 over `duration` frames, with a smooth start and stop */
static float smooth(int t, int duration) {
	float k = t <= 0 ? 0 : t >= duration ? 1 : (float)t / (float)duration;
	return k * k * (3 - 2 * k);
}

static Spot over(int x, int y, float up) {
	return (Spot){ (float)x, (float)y, (float)D.objs.guardian.z, 0, 0, up };
}

static Spot between(Spot a, Spot b, float k) {
	#define MIX(m) (a.m + (b.m - a.m) * k)
	return (Spot){ MIX(x), MIX(y), MIX(z), MIX(u), MIX(v), MIX(up) };
	#undef MIX
}

/* The side of him the guardian stood on */
static float his_side(void) {
	const GuardianStage *g = &D.objs.guardian;
	return g->x + g->y >= bn6_player_x() + bn6_player_y() ? 1 : -1;
}

/* Beside MegaMan, `round` of the way about him: behind his back first */
static Spot beside_him(float round) {
	Spot s = { (float)bn6_player_x(), (float)bn6_player_y(), (float)bn6_player_z(), 0, 0, CHEST };
	s.u = his_side() * RING_W * cosf(round * TURN);
	s.v = -RING_H * sinf(round * TURN);
	return s;
}

/* MegaMan turns to where it is */
static void looks_at(Spot s) {
	float px = (float)bn6_player_x(), py = (float)bn6_player_y();
	float u = s.x + s.y - px - py + s.u, v = (s.y - s.x - py + px) / 2 + s.v;
	int face = ((int)lroundf(atan2f(u, -2 * v) * 8 / TURN) + 8) & 7;
	if (face == C.looks) return;
	C.looks = face;
	emu_write8(BN6_PLAYER_FACING, (uint8_t)face);
	emu_write8(BN6_PLAYER_ANIM, (uint8_t)face);
}

/* One part of what follows the battle; how much it hovers */
static float follows(void) {
	const GuardianStage *g = &D.objs.guardian;
	int t = C.since;
	Spot rests = beside_him(0);
	C.lit = 256;
	C.dusk = DUSK;
	switch (C.part) {
	case LEFT_THERE:
		C.dusk = (int)(DUSK * smooth(t - SEEPS_OUT, FALLS));
		C.at = over(g->x, g->y, CHEST - (CHEST - OVER) * smooth(t - ALONE, 30));
		C.lit = (int)(256 * smooth(t - SEEPS_OUT, ALONE - SEEPS_OUT));
		return smooth(t - ALONE, 30);
	case ROUND_HIM: {
		float round = smooth(t - COMES_OVER + 8, IS_ROUND - COMES_OVER);
		C.at = between(over(g->x, g->y, OVER), beside_him(round), smooth(t, COMES_OVER));
		C.behind = round > .02f && round < .48f;
		looks_at(C.at);
		return 1 - smooth(t, 20) + smooth(t - IS_ROUND, 20);
	}
	case STAYS:
		C.at = rests;
		return 1;
	default: {
		/* (it stands still up there, for as long as that takes to read) */
		rests.up += HIGHER * smooth(C.part == LOOKS_UP ? t - 14 : 99, 44);
		C.at = rests;
		if (C.part == LOOKS_UP) return 1 - smooth(t, 14);
		C.dusk = DUSK - (int)(DUSK * smooth(t, lasts[GOES_AHEAD]));
		float k = smooth(t, 2 * lasts[GOES_AHEAD]);
		C.at = between(rests, over(D.objs.exit_x, D.objs.exit_y, OVER), 2 * k);
		looks_at(C.at);
		return 0;
	}
	}
}

/* On the pad it goes ahead by, until the way there is open, and then in */
static float on_the_pad(void) {
	bool open = C.phase == ARENA_OPEN;
	int t = open ? C.t - SEAL_OPEN - 10 : 0;
	C.at = over(D.objs.exit_x, D.objs.exit_y, OVER);
	C.lit = open ? 256 - (int)(256 * smooth(t - DROPS / 2, DROPS / 2)) : flag_get(LAYER_EXIT_OPEN_FLAG) ? 0 : 256;
	if (t <= 0) return 1;
	float k = t < DROPS ? (float)t / DROPS : 1;
	C.at.up = OVER * (1 - k * k);
	return 0;
}

/* In the arena's middle until the body is there, and then a glow in that,
 * brighter with its words */
static float in_wait(void) {
	const GuardianStage *g = &D.objs.guardian;
	C.at = over(g->x, g->y, OVER);
	if (!flag_get(LAYER_BOSS_APPEAR_FLAG)) {
		C.inside = 0;
		C.lit = 256;
		return 1;
	}
	if (++C.inside < GOES_IN) {
		C.lit = 256 - 256 * C.inside / GOES_IN;
		return 1;
	}
	C.body = true;
	C.at.up = CHEST;
	if (C.phase == ARENA_TITLE || C.phase == ARENA_AFTER) C.lit = talk_voice() == 'V' ? 190 + (int)(50 * sinf((float)C.clock * TURN / 40)) : 90;
	return 0;
}

void caller_stage(int phase, int t) {
	if (!C.here && !C.ahead) return;
	C.phase = phase;
	C.t = t;
	++C.clock;
	/* (out of a battle, a menu, a fade or from under a card it comes up again) */
	if (D.frame != C.frame + 1 || seen.fade || cinema_busy()) C.shown = 0;
	else if (C.shown < FADES_IN) ++C.shown;
	C.frame = D.frame;
	C.lit = C.dusk = 0;
	C.body = C.behind = false;
	float hovers = C.ahead ? on_the_pad() : phase == ARENA_FALL ? follows() : in_wait();
	C.lit = C.lit * C.shown / FADES_IN;
	C.at.u += 2.f * hovers * sinf((float)C.clock * TURN / 170);
	C.at.up += 2.5f * hovers * sinf((float)C.clock * TURN / 110);
}

/* The camera stays with the two of them while it is at MegaMan */
int caller_lean(int apart) {
	if (!C.here && !C.ahead) return 0;
	return (int)((float)apart / 2 * (C.part > ROUND_HIM ? 1 : C.part == ROUND_HIM ? smooth(C.since, COMES_OVER) : 0));
}

void caller_describe(FILE *f) {
	static const char *const part[PARTS] = { "left", "round", "stays", "looks-up", "goes" };
	if (!C.here && !C.ahead) { fprintf(f, "caller none\n"); return; }
	fprintf(f, "caller %s\ncallerlight %d\n", C.ahead ? !C.lit && flag_get(LAYER_EXIT_OPEN_FLAG) ? "gone" : C.phase == ARENA_OPEN && C.t > SEAL_OPEN + 10 ? "drops" : "ahead"
		: C.phase == ARENA_FALL ? part[C.part < PARTS ? C.part : GOES_AHEAD] : C.body ? "body" : "waits", C.lit);
}

/* ---- the picture ---- */

/* A pixel `k` of 256 of the way to the light's colour */
static PictureInk warmer(PictureInk ink, int k, int r, int g, int b) {
	uint32_t c = picture_colour(ink);
	int cr = (int)(c & 255), cg = (int)(c >> 8 & 255), cb = (int)(c >> 16 & 255);
	cr += (r - cr) * k / 256;
	cg += (g - cg) * k / 256;
	cb += (b - cb) * k / 256;
	return picture_ink((c & 0xFF000000u) | (uint32_t)cr | (uint32_t)cg << 8 | (uint32_t)cb << 16);
}

enum { GLOW = 15, POOL_W = 17, POOL_H = 8 };

typedef struct { int x, y, floor, him_x, him_y; } Where;

/* Whether it is behind MegaMan at (x, y): that pixel has one of his colours,
 * where he stands. (No layer names him: a floor with a light of BN6's own
 * blended over it has none either, and the PSP's core names nothing.) */
static bool hidden(PictureInk c, int x, int y, const Where *s) {
	if (!C.behind || x < s->him_x - 14 || x > s->him_x + 14 || y < s->him_y - 32 || y > s->him_y + 4) return false;
	for (int i = 1; i < 16; ++i) if (C.his[i] == picture_rgb555(c)) return true;
	return false;
}

/* What it puts on the floor under it, on the map alone */
static void pool(PictureInk *px, const Where *s) {
	for (int j = -POOL_H; j <= POOL_H; ++j) for (int i = -POOL_W; i <= POOL_W; ++i) {
		int x = s->x + i, y = s->floor + j, off = i * i * 256 / (POOL_W * POOL_W) + j * j * 256 / (POOL_H * POOL_H);
		if (off >= 256 || x < 0 || y < 0 || x >= EMU_W || y >= EMU_H) continue;
		PictureInk *p = &px[y * EMU_W + x];
		if (hidden(*p, x, y, s) || chat_box_has(*p, x, y)) continue;
		*p = warmer(*p, (256 - off) * C.lit / 256 * 90 / 256, 255, 232, 140);
	}
}

static void light(PictureInk *px, const Where *s) {
	for (int j = -GLOW; j <= GLOW; ++j) for (int i = -GLOW; i <= GLOW; ++i) {
		int x = s->x + i, y = s->y + j, off = i * i + j * j;
		if (off > GLOW * GLOW || x < 0 || y < 0 || x >= EMU_W || y >= EMU_H) continue;
		PictureInk *p = &px[y * EMU_W + x];
		if (hidden(*p, x, y, s) || chat_box_has(*p, x, y)) continue;
		if (off <= 2 && !C.body) { *p = warmer(*p, C.lit, 255, 246, 204); continue; }
		int far = GLOW * GLOW - off, k = 300 * 9 / (9 + off) + 40 * far / (GLOW * GLOW);
		*p = warmer(*p, (k > 230 ? 230 : k) * C.lit / 256, 255, 222, 112);
	}
}

static uint32_t darker(uint32_t c, int by) {
	uint32_t k = 256 - (uint32_t)by;
	return (c & 0xFF000000u) | ((c & 0xFF00FFu) * k >> 8 & 0xFF00FFu) | ((c & 0xFF00u) * k >> 8 & 0xFF00u);
}

/* A pixel `near` of 256 in the light: warmer by that */
static uint32_t lamplit(uint32_t c, int near) {
	int r = (int)(c & 255) + near * 44 / 256, g = (int)(c >> 8 & 255) + near * 18 / 256, b = (int)(c >> 16 & 255) - near * 44 / 256;
	return (c & 0xFF000000u) | (uint32_t)(r > 255 ? 255 : r) | (uint32_t)(g > 255 ? 255 : g) << 8 | (uint32_t)(b < 0 ? 0 : b) << 16;
}

/* The rest of the layer darker, and what is near it in its light: BN6's
 * chat box as it is */
static void dusk(PictureInk *px, const Where *s) {
	enum { NEAR = 2048 };   /* (the square of 45 pixels) */
	for (int y = 0; y < EMU_H; ++y) {
		PictureInk *row = px + y * EMU_W, was = row[0], dark = picture_ink(darker(picture_colour(was), C.dusk));
		bool box = chat_box_row(y);
		int dy = (y - s->y) * (y - s->y);
		for (int x = 0; x < EMU_W; ++x) {
			PictureInk c = row[x];
			if (box && chat_box_has(c, x, y)) continue;
			int off = dy + (x - s->x) * (x - s->x);
			if (off < NEAR) {
				row[x] = picture_ink(lamplit(darker(picture_colour(c), C.dusk * off / NEAR), (NEAR - off) * C.dusk / DUSK * 256 / NEAR));
				continue;
			}
			/* (many of one colour side by side) */
			if (c != was) was = c, dark = picture_ink(darker(picture_colour(c), C.dusk));
			row[x] = dark;
		}
	}
}

void caller_picture(void) {
	int cover = director_cover();
	if (C.lit <= 0 || !D.active || D.town || (cover != COVER_NONE && cover != COVER_CHAT)) return;
	SDL_Point p = cinema_point((int)lroundf(C.at.x), (int)lroundf(C.at.y), (int)lroundf(C.at.z)), him = cinema_point(seen.px, seen.py, D.objs.guardian.z);
	Where s = { .x = p.x - P.core_x + (int)lroundf(C.at.u), .floor = p.y - P.core_y + (int)lroundf(C.at.v), .him_x = him.x - P.core_x, .him_y = him.y - P.core_y };
	s.y = s.floor - (int)lroundf(C.at.up);
	/* (BN6's chat box as it is on layers nobody else has looked for) */
	PictureInk *px = emu_picture_inks();
	chat_box_find(emu_video_inks(), seen.chat);
	if (!C.body) pool(px, &s);
	light(px, &s);
	if (C.dusk) dusk(px, &s);
}
