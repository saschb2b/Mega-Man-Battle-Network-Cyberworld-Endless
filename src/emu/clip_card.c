/* The movie's own 240 x 160 canvas, in mGBA's red-low pixel order.
 * No SDL renderer, live sound, gameplay RNG or wall clock. */
#include "clip_card.h"

#include "battle_tape.h"
#if CW_BATTLE_CLIPS

#include <stdlib.h>

#include "clip_brand.h"
#include "clip_closing.h"
#include "clip_mov.h"
#include "clip_opening.h"
#include "duel_record.h"
#include "pixfont.h"
#include "rom_text.h"

#define RGB(r,g,b) ((uint32_t)(r) | (uint32_t)(g) << 8 | (uint32_t)(b) << 16)
#define INK RGB(5, 10, 32)
#define ICE RGB(79, 237, 255)
#define GOLD RGB(255, 202, 39)
#define WHITE RGB(255, 255, 252)
#define ROWS(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define WIDTH(a) ((int)sizeof((a)[0]) - 1)

static uint32_t blend(uint32_t a, uint32_t b, unsigned t) {
	unsigned rb = 0xff00ff, g = 0xff00;
	return (((a & rb)*(256-t) + (b & rb)*t) >> 8 & rb) |
	       (((a & g)*(256-t) + (b & g)*t) >> 8 & g);
}

void clip_watermark(uint32_t *pixels) {
	for (int y = 0; y < ROWS(clip_stamp); ++y) {
		uint32_t *p = pixels + (y + 5)*EMU_W + EMU_W - WIDTH(clip_stamp) - 6;
		for (int x = 0; x < WIDTH(clip_stamp); ++x) {
			char c = clip_stamp[y][x];
			if (c != ' ') p[x] = blend(p[x], clip_palette[c - 'A'], 78);
		}
	}
}

static void box(uint32_t *p, int x, int y, int w, int h, uint32_t color) {
	for (int r = y; r < y + h && r < EMU_H; ++r)
		if (r >= 0)
			for (int c = x < 0 ? 0 : x; c < x + w && c < EMU_W; ++c) p[r*EMU_W + c] = color;
}

/* A forward lean, dark extrusion and bright fill for the names. */
static void letters(uint32_t *p, int x, int y, const char *s, int k, bool shadow) {
	int bold = k / 2, edge = shadow ? (k + 1) / 2 : 0;
	for (int ch; (ch = text_next(&s)) != 0;) {
		const PixLetter *l = pixfont_letter(ch);
		for (int r = 0; r < PIXFONT_H; ++r) {
			int lean = k > 1 ? (6 - r)*k/3 : 0;
			uint32_t tint = shadow ? INK : WHITE;
			for (int c = 0; c < l->w; ++c) {
				if (!(l->row[r] >> c & 1)) continue;
				box(p, x + lean + c*k - edge, y + r*k - edge, k + bold + 2*edge, k + 2*edge + (shadow ? k : 0), tint);
			}
		}
		x += (l->w + 1)*k;
	}
}

static void label(uint32_t *p, int x, int y, const char *s, int k) {
	letters(p, x, y, s, k, true);
	letters(p, x, y, s, k, false);
}

static int clash_flash(int f) {
	return f >= 28 && f < 33 ? (33-f)*14 : 0;
}

/* Blue and scarlet teams rush a lightning seam. The impact lands on
 * the first downbeat. The second kick splits the centre. */
static void clash(uint32_t *p, int f) {
	int flash = clash_flash(f);
	for (int y = 0; y < EMU_H; ++y) {
		int bolt = 120 + (80-y)/9 + abs((y+6)%33-16)/2 - 4;
		for (int x = 0; x < EMU_W; ++x) {
			int d = x - bolt, dist = abs(d);
			uint32_t deep = d < 0 ? RGB(6,16,66) : RGB(68,5,45);
			uint32_t hot = d < 0 ? RGB(0,141,255) : RGB(255,57,19);
			uint32_t light = d < 0 ? ICE : GOLD;
			int sweep = (d < 0 ? x : 239-x) + y/3 + 240 - (f*5)%240;
			int glow = dist < 86 ? 221 - dist*2 : 49;
			if (sweep % 64 < 19) glow += 23;
			if ((x + (y & 2)) % 4 == 0 && y % 2 == 0) glow -= 38;
			uint32_t c = blend(deep, hot, (unsigned)glow);
			if (dist == 7 || dist == 5) c = light;
			if (dist < 5) c = dist < 2 ? WHITE : light;
			if (f < 16 && dist < 8) c = INK;
			if (y > 140) c = blend(c, INK, (unsigned)(y-140)*8);
			if (flash && dist < flash/4) c = WHITE;
			p[y*EMU_W + x] = flash ? blend(c, WHITE, (unsigned)flash) : c;
		}
	}
	for (int i = 0; i < 54; ++i) {
		int side = i % 2 ? 1 : -1;
		int speed = i%7 + 4, reach = (f*speed + i*31) % 147;
		int x = 120 + side*reach, y = 75 + reach*(i*17%35-17)/27;
		box(p, x, y, i%9 + 1, 1 + (i%7 == 0), i%3 ? GOLD : WHITE);
	}
}

/* One side of the player's frame in a slot of the face-off. */
typedef struct { int x, y, w, h; } Slot;
static Slot place(int slot, int foes) {
	if (!slot || foes < 2) return (Slot){ slot ? 187 : 53, 93, 94, 110 };
	if (foes == 2) return (Slot){ slot == 1 ? 170 : 202, slot == 1 ? 68 : 119, 62, 56 };
	if (foes == 3 && slot == 3) return (Slot){ 187, 120, 58, 52 };
	int cols = foes > 4 ? 3 : 2;
	return (Slot){ 134 + (2*((slot-1)%cols)+1)*52/cols, (slot-1)/cols ? 121 : 68, 100/cols, 49 };
}

static void fighter(uint32_t *p, const ClipMatch *m, int slot, int f, int shift) {
	const ClipShot *shot = m->shot;
	ClipArea a = shot->area[slot];
	if (!a.x1) return;
	Slot s = place(slot, m->foes);
	int w = a.x1 - a.x0, h = a.y1 - a.y0;
	if (slot && m->names > 3) {
		int extra = 10*(m->names-3);
		s.y += extra/2;
		s.h -= extra/2;
	}
	int width = s.w, height = width*h/w;
	if (height > s.h) { height = s.h; width = height*w/h; }
	int left = s.x - width/2 + (slot ? shift : -shift), top = s.y - height/2;
	if (m->duel.active && top + height > 143) top = 143 - height;
	for (int pass = 0; pass < 2; ++pass) {
		for (int y = 0; y < height; ++y) {
			for (int x = 0; x < width; ++x) {
				int i = (a.y0 + y*h/height)*EMU_W + a.x0 + x*w/width;
				if (shot->mask[i] != slot+1) continue;
				if (!pass) box(p, left+x-1, top+y-1, 3, 5, INK);
				else box(p, left+x, top+y, 1, 1, f < 16 ? INK : shot->pixels[i]);
			}
		}
	}
}

static void name(uint32_t *p, const char *s, int x, int y, int max) {
	int w = pixfont_width(s, 1);
	int k = w > 51 ? 1 : max;
	label(p, x - (w+2)*k/2, y - 7*k/2, s, k);
}

static void banners(uint32_t *p, const ClipMatch *m, int offset) {
	int rows = m->names > 3 ? m->names : 3;
	for (int y = 0; y < rows*10 + 5; ++y) {
		int d = 122 - y/3;
		box(p, -offset, y, d, 1, y < 31 ? INK : ICE);
		box(p, d+3+offset, y, EMU_W-d, 1, y < rows*10+1 ? INK : GOLD);
	}
	name(p, "MEGAMAN", 57-offset, 15, 2);
	if (!m->names) name(p, "ENCOUNTER", 180+offset, 14, 1);
	for (int i = 0; i < m->names; ++i) {
		char text[48];
		int count = m->foe[i].count;
		if (count > 1) snprintf(text, sizeof text, "%s x%d", m->foe[i].name, count);
		else snprintf(text, sizeof text, "%s", m->foe[i].name);
		name(p, text, 180+offset, rows*5 + 5*(2*i+1-m->names), m->names > 1 ? 1 : 2);
	}
}

static void flare(uint32_t *p, int x, int y, int radius) {
	for (int d = 1; d <= radius; ++d) {
		int h = 1 + radius/(d+2);
		uint32_t c = d < radius/3 ? WHITE : GOLD;
		box(p, x-d, y-h/2, 1, h, c);
		box(p, x+d, y-h/2, 1, h, c);
	}
	box(p, x-1, y-radius/3, 3, radius*2/3, WHITE);
}

/* The middle glyph has its own wider strokes so it reads even at
 * the end of the hit, when it has shrunk back into the seam. */
static void versus(uint32_t *p, int f, int jolt) {
	static const char mark[][23] = {
		"###     ###  ######## ",
		"###     ### ######### ",
		"###     ### ###       ",
		" ###   ###  ###       ",
		" ###   ###  ########  ",
		" ###   ###   ######## ",
		"  ### ###         ### ",
		"  ### ###         ### ",
		"   #####   ########## ",
		"    ###    #########  ",
	};
	int k = f < 19 ? 4 : f < 21 ? 3 : 2;
	int edge = k + 1;
	for (int pass = 0; pass < 2; ++pass) {
		for (int r = 0; r < ROWS(mark); ++r) {
			int x = 120 + jolt - 11*k + (5-r)*k/3;
			int y = 85 - jolt + (r-5)*k;
			for (int c = 0; mark[r][c]; ++c) {
				if (mark[r][c] != '#') continue;
				if (!pass) box(p, x+c*k-edge, y-edge, k+2*edge, k+3*edge, INK);
				else box(p, x+c*k, y, k, k, r < 4 ? WHITE : r < 8 ? GOLD : RGB(255,131,12));
			}
		}
	}
}

static void impact(uint32_t *p, int f) {
	/* The second kick splits the centre and throws a fan of hot pixels. */
	int age = f - 28;
	for (int i = 0; i < 114 && age >= 0; ++i) {
		int t = age - i%15;
		if (t < 0 || t > 21) continue;
		int vx = (i%2 ? 1 : -1)*(i%9 + 1);
		int x = 120 + vx*t, y = 85 + (i*13%21-12)*t + t*t/4;
		box(p, x-1, y-1, 3, 3, RGB(238,69,12));
		box(p, x, y, 1, 1, WHITE);
		if (i%13 == 0) flare(p, x, y, 6);
	}
}

static void matchup(uint32_t *p, const ClipMatch *m, int f) {
	static const int shake[] = { 4, -4, 3, -2, 1, -1 };
	int age = f >= 28 ? f-28 : f-16;
	int jolt = age >= 0 && age < ROWS(shake) ? shake[age] : 0;
	int rush = f < 9 ? 9-f : f > 61 ? (f-61)*2 : 0;
	int shift = rush*rush*3/4 + jolt;
	clash(p, f);
	if (m->shot) {
		for (int i = 0; i <= m->foes; ++i) fighter(p, m, i, f, shift);
	}
	if (m->shot && f >= 5 && f < 16) {
		int radius = 54 - abs(11-f)*8;
		flare(p, 66, 65, radius);
		flare(p, 179, 73, radius);
	}
	if (!m->shot) {
		/* Even a missing frame or allocation failure can save the tape. */
		banners(p, m, shift);
		versus(p, f < 16 ? 22 : f, jolt);
		return;
	}
	if (f < 16) return;
	int offset = f < 21 ? (21-f)*(21-f)*4 : jolt;
	banners(p, m, offset);
	impact(p, f);
	if (f < 40) versus(p, f, jolt);
	if (f >= 39 && f < 45) flare(p, 120, 85, 6*(45-f));
	if (f < 20) {
		for (int i = 0; i < EMU_W*EMU_H; ++i) p[i] = blend(p[i], WHITE, (unsigned)(20-f)*48);
	}
}

/* A receding net and travelling packets behind the title. Keep all
 * motion outside the code and its four-module quiet zone. */
static void net(uint32_t *p, int f) {
	for (int y = 0; y < EMU_H; ++y) {
		for (int x = 0; x < EMU_W; ++x) {
			int dx = x - 68, dy = y - 59;
			int light = 224 - (dx*dx + dy*dy)/51;
			int u = x + 2*y, v = 480 + x - 2*y;
			if (light < 0) light = 0;
			uint32_t c = blend(RGB(4,11,36), RGB(12,117,129), (unsigned)light);
			if (!(u%48) || !(v%48)) c = blend(c, ICE, 31);
			if (!(u%48) && !(v%48)) c = RGB(36,123,151);
			p[y*EMU_W + x] = c;
		}
	}
	for (int i = 0; i < 17; ++i) {
		int x = (58*i + 2*f) % 288, y = 24*(i*7%12) - x/2;
		box(p, x-1, y-1, 3, 3, RGB(41,166,185));
		box(p, x, y, 1, 1, WHITE);
	}
}

typedef struct { const char *data; int w, h; } Art;
#define ART(a) ((Art){ (const char *)&(a), WIDTH(a), ROWS(a) })

static void shine(uint32_t *p, Art image, int y, int f, int scale) {
	if (f < 0) return;
	int slide = f < 6 ? (6-f)*(6-f) : 0;
	int w = image.w*scale/10;
	for (int r = 0; r < image.h*scale/10; ++r) {
		for (int c = 0; c < w; ++c) {
			char v = image.data[(r*10/scale)*(image.w+1) + c*10/scale];
			if (v == ' ') continue;
			int x = 65 + c - w/2 - slide;
			int glint = abs(x + (y+r)/3 - (f-8)*9);
			uint32_t color = clip_palette[v-'A'];
			if (glint < 12 && v != 'A') color = blend(color, WHITE, (unsigned)(12-glint)*19);
			box(p, x, y+r, 1, 1, color);
		}
	}
}

static void signature(uint32_t *p, int f) {
	net(p, f);
	shine(p, ART(clip_loop), 20, f, 10);
	shine(p, ART(clip_cyberworld), 92, f-3, 14);
	shine(p, ART(clip_endless), 112, f-6, 14);
	if (f >= 19 && f < 28) flare(p, 101, 28, 17-abs(f-23)*4);
	box(p, 135, 23, 96, 96, RGB(14,206,169));
	for (int y = 0; y < ROWS(clip_qr); ++y)
		for (int x = 0; x < WIDTH(clip_qr); ++x)
			box(p, 138 + 2*x, 26 + 2*y, 2, 2, clip_qr[y][x] == '#' ? INK : WHITE);
	const char *s = "SCAN TO DOWNLOAD";
	label(p, 183 - pixfont_width(s, 1)/2, 126, s, 1);
}

/* The squad's name alone doesn't say whose time to beat. Keep the
 * terms below the matchup, and the verdict below the closing code. */
static void duel_band(uint32_t *p, const ClipMatch *m, bool result) {
	const char *kind = !m->duel.target ? "NETBATTLE" : m->duel.no_hit ? "NO-HIT RACE" : "TIME TRIAL";
	char line[80], mine[16], his[16];
	box(p, 0, 145, EMU_W, 15, INK);
	box(p, 0, 145, 120, 1, ICE);
	box(p, 120, 145, 120, 1, GOLD);
	if (!result) {
		if (m->duel.target) {
			duel_clock(his, m->duel.target);
			snprintf(line, sizeof line, "PROTOMAN  " PIXFONT_DOT "  %s  " PIXFONT_DOT "  %s", kind, his);
		} else snprintf(line, sizeof line, "PROTOMAN  " PIXFONT_DOT "  %s", kind);
	} else if (m->finish.his) {
		duel_clock(mine, m->finish.mine);
		duel_clock(his, m->finish.his);
		snprintf(line, sizeof line, "MEGAMAN %s", mine);
		label(p, 6, 149, line, 1);
		snprintf(line, sizeof line, "PROTOMAN %s", his);
		label(p, 234 - pixfont_width(line, 1), 149, line, 1);
		bool won = m->finish.result == DUEL_FASTER || m->finish.result == DUEL_CLEAN;
		box(p, 101, 146, 38, 14, won ? RGB(0, 105, 128) : RGB(164, 30, 55));
		snprintf(line, sizeof line, "%s", director_duel_mark(m->finish.result));
	} else snprintf(line, sizeof line, "%s  " PIXFONT_DOT "  %s", kind, director_duel_mark(m->finish.result));
	label(p, 120 - pixfont_width(line, 1)/2, 149, line, 1);
}

bool clip_card_write(ClipVideo *v, uint32_t *pixels, const ClipMatch *m, unsigned frame) {
	_Static_assert(ROWS(clip_opening) == CLIP_INTRO * CLIP_RATE * 2 / 30, "opening length");
	_Static_assert(ROWS(clip_closing) == CLIP_OUTRO * CLIP_RATE * 2 / 30, "closing length");
	if (frame < CLIP_INTRO) {
		matchup(pixels, m, (int)frame);
		if (m->duel.active) duel_band(pixels, m, false);
		return clip_video_card(v, pixels, clip_opening, frame);
	}
	frame -= CLIP_INTRO;
	signature(pixels, (int)frame);
	if (m->duel.active) duel_band(pixels, m, true);
	return clip_video_card(v, pixels, clip_closing, frame);
}
#endif
