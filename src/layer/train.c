/* ChargeMan's train (train.h). BN6 starts its ride from a station's scene
 * and enters the next map itself as it ends. Here the director starts it in
 * the black of the exit pad's warp and it stops in its own last black,
 * where the next layer is made: one halfword (BN6_TRAIN_LEAVES) keeps it
 * there. Its line 0 has our course and words (docs/rom/field-games.md). */
#include "train.h"

#include <string.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "bn6_train.h"
#include "bytes.h"
#include "claims.h"
#include "cross_tricks.h"
#include "economy.h"
#include "emu.h"
#include "mapslot.h"
#include "net.h"
#include "net_train.h"
#include "rom.h"
#include "run.h"
#include "thumb_reloc.h"
#include "train_words.h"

#define LEAVES_NOT  0xE012u  /* b, for BN6_TRAIN_LEAVES' beq: on to the frame's end whether the fade runs or not */
#define RIDE_DRIVEN 8        /* BN6_TRAIN_PART: MegaMan at the throttle */
#define STEP_LEAVES 8        /* BN6_TRAIN_STEP: its last fade */

static struct {
	bool stops;            /* the layer's exit has it, its course in the map's slot */
	bool paid;             /* the ride's last words picked by its faces */
	uint32_t says;         /* its text archive */
	int frames;            /* since it was boarded */
	TrainCourse course;
	int8_t way[TRAIN_TILES];
} T;

/* What the passengers pay by the faces still green: a full car as much as
 * a blue Mystery Data's zenny */
static void fares(int pay[BN6_TRAIN_FACES]) {
	int all = econ_payout(ECON_BLUE, run.depth, 0);
	for (int i = 0; i < BN6_TRAIN_FACES; ++i) pay[i] = all * (i + 1) / BN6_TRAIN_FACES / 10 * 10;
}

static uint32_t words(void) {
	static TextArchive t;
	static uint8_t bytes[TEXT_ARCHIVE_MAX];
	TrainTalk w;
	train_talk(&w);
	w.walls = T.course.walls;
	fares(w.pay);
	ta_begin(&t);
	ta_train(&t, &w);
	int len = ta_build(&t, bytes);
	return t.full ? 0 : mapslot_alloc(bytes, len);
}

/* The byte that names the map's battle background, which the ride runs
 * under: another game's area has its battles' */
static void sky(int group, int number, int backdrop) {
	uint32_t maps = emu_read32(BN6_TRAIN_SKIES + 4u * (uint32_t)(group - 0x80));
	if (maps) emu_write8(maps + (uint32_t)number, (uint8_t)(backdrop >= 0 ? backdrop : R.data[maps - 0x08000000u + (uint32_t)number]));
}

/* `n` bytes of the game's code at `from` as they run at `to` */
static void moved(uint8_t *out, uint32_t from, uint32_t n, uint32_t to) {
	const uint8_t *code = R.data + (from - 0x08000000u);
	uint32_t target;
	memcpy(out, code, n);
	for (uint32_t i = 0; i + 4 <= n; i += 2)
		if (thumb_bl_read(code, i, from, &target)) thumb_bl_write(out, i, to, target);
}

/* The sky before the bar, as a battle has them: BN6's three lines run
 * under small ones, and another game's unpacked last wipes the bar out */
static void sky_first(void) {
	enum { BAR = BN6_TRAIN_SETS_SKY - BN6_TRAIN_SETS_BAR, SKY = BN6_TRAIN_SETS_SONG - BN6_TRAIN_SETS_SKY };
	uint8_t code[BAR + SKY];
	moved(code, BN6_TRAIN_SETS_SKY, SKY, BN6_TRAIN_SETS_BAR);
	moved(code + SKY, BN6_TRAIN_SETS_BAR, BAR, BN6_TRAIN_SETS_BAR + SKY);
	emu_write(BN6_TRAIN_SETS_BAR, code, sizeof code);
}

void train_install(int group, int number, int backdrop) {
	memset(&T, 0, sizeof T);
	if (run.side_kind != LAYER_NORMAL || !run_train_at(run.depth)) return;
	uint8_t script[TRAIN_BYTES];
	train_course(&T.course, run.seed, run.depth, run_train_tier(run.depth));
	train_course_way(&T.course, T.way);
	uint32_t course = mapslot_alloc(script, train_script(&T.course, script));
	T.says = words();
	T.stops = course && T.says;
	if (!T.stops) return;
	claims_begin("the train (train.c)");
	emu_write32(BN6_TRAIN_COURSES, course);
	emu_write32(BN6_TRAIN_LENGTHS, (uint32_t)T.course.goal);
	emu_write32(BN6_TRAIN_TEXTS, T.says);
	put16(script, LEAVES_NOT);
	emu_write(BN6_TRAIN_LEAVES, script, 2);
	emu_write8(BN6_TRAIN_OPENS, BN6_TRAIN_FROM_BLACK);
	sky(group, number, backdrop);
	sky_first();
	claims_end();
}

bool train_waits(void) { return T.stops; }

void train_board(void) {
	static const uint8_t anew[BN6_TRAIN_BYTES];
	int full = cross_trick(TRICK_TRAIN) ? BN6_TRAIN_FULL / 2 : BN6_TRAIN_FULL;
	claims_begin("the train's steam (train.c)");
	emu_write8(BN6_TRAIN_FULL_LET_GO, (uint8_t)full);
	emu_write8(BN6_TRAIN_FULL_HELD, (uint8_t)full);
	emu_write8(BN6_TRAIN_FULL_GLOWS, (uint8_t)full);
	claims_end();
	emu_write(BN6_TRAIN, anew, sizeof anew);
	T.paid = false;
	T.frames = 0;
	emu_write8(emu_read32(BN6_TOOLKIT), BN6_MODE_TRAIN);
}

static bool arrived(void) { return emu_read8(BN6_TRAIN_FLAGS) & BN6_TRAIN_ARRIVED; }

int train_faces(void) {
	int green = BN6_TRAIN_FACES - emu_read8(BN6_TRAIN_ANGRY);
	return !arrived() ? 0 : green > 1 ? green : 1;
}

/* Its last words and what they pay: those for the faces it arrives with, in
 * the place of the script the ride asks for */
static void reckon(void) {
	uint8_t script[2];
	put16(script, emu_read16(T.says + 2u * (uint32_t)(TRAIN_PAYS + train_faces() - 1)));
	claims_begin("the train's fares (train.c)");
	emu_write_data(T.says + 2 * BN6_TRAIN_AFTER, script, sizeof script);
	claims_end();
	T.paid = true;
}

bool train_rides(void) {
	++T.frames;
	if (!T.paid && arrived()) reckon();
	return emu_read8(BN6_TRAIN_STEP) != STEP_LEAVES || emu_read8(BN6_FADE_ACTIVE) == 1;
}

void train_alight(void) { emu_write8(emu_read32(BN6_TOOLKIT), BN6_MODE_GAME); }

/* ---- a driver's eyes ---- */

static bool on(void) { return T.stops && emu_read8(emu_read32(BN6_TOOLKIT)) == BN6_MODE_TRAIN; }

/* The frames until the Mettaur at `at` hops: BN6 counts 31 on a track, then
 * four out of sight, and three more until it stands again */
static int hops_in(uint32_t at) {
	int step = emu_read8(at + 9) / 4, left = (int)emu_read32(at + 0x10) + 1;
	return step == 0 ? left + 4 : step == 1 ? left : step == 2 ? left + 39 : left + 35;
}

static void look_ahead(TrainView *v) {
	uint32_t engine = BN6_TRAIN_PIECES;
	int x0 = (int16_t)emu_read16(engine + 0x2C);
	v->met_x = BN6_TRAIN_PIECES_MOST * BN6_TRAIN_PIECE_BYTES;
	for (uint32_t i = 1; i < BN6_TRAIN_PIECES_MOST; ++i) {
		uint32_t at = engine + i * BN6_TRAIN_PIECE_BYTES;
		int x = (int16_t)emu_read16(at + 0x2C) - x0, track = emu_read8(at + 5);
		if (!(emu_read8(at) & 1) || emu_read8(at + 1) != BN6_TRAIN_PIECE_KIND || emu_read8(at + 4) != BN6_COURSE_METTAUR || emu_read8(at + 7)) continue;
		if (x < -40 || x >= v->met_x) continue;
		v->met = true;
		v->met_x = x;
		v->met_on = track;
		v->met_to = track != 1 ? 1 : 2 - emu_read8(at + 0x14);
		v->met_in = hops_in(at);
	}
}

unsigned train_asks(void) {
	enum { ASK_A = 1 << 0, ASK_UP = 1 << 4, ASK_DOWN = 1 << 6 };
	if (!on()) return 0;
	/* (his words paged on) */
	if (emu_read8(BN6_TRAIN_PART) != RIDE_DRIVEN) return T.frames / 4 & 1 ? ASK_A : 0;
	int flags = emu_read8(BN6_TRAIN_FLAGS);
	uint32_t rams = emu_read32(BN6_TRAIN_RAM_SPEED);
	TrainView v = { .way = emu_read32(BN6_TRAIN_WAY), .speed = (int)(rams ? rams : emu_read32(BN6_TRAIN_SPEED)), .track = emu_read8(BN6_TRAIN_TRACK),
		.lacks = emu_read8(BN6_TRAIN_FULL_HELD) - (int)emu_read32(BN6_TRAIN_CHARGE), .deaf = (flags & BN6_TRAIN_DEAF) != 0 };
	look_ahead(&v);
	int keys = train_drive(&T.course, T.way, &v);
	/* (UP and DOWN by the press: with A held a frame alone is none to it) */
	unsigned turn = T.frames & 2 ? 0 : keys & TRAIN_KEY_UP ? ASK_UP : keys & TRAIN_KEY_DOWN ? ASK_DOWN : 0;
	return turn | (keys & TRAIN_KEY_HOLD ? ASK_A : 0);
}

void train_describe(FILE *f) {
	fprintf(f, "train %s\n", !T.stops ? "none" : on() ? "rides" : "waits");
	if (!T.stops) return;
	fprintf(f, "traincourse %d tiles tier %d walls %d\n", T.course.goal, T.course.tier, T.course.walls);
	if (!on()) return;
	int flags = emu_read8(BN6_TRAIN_FLAGS);
	fprintf(f, "trainstep %d %d\ntraintile %d\ntraintrack %d\ntrainangry %d\ntraincharge %d of %d\ntrainrams %d\ntrainarrived %d\n", emu_read8(BN6_TRAIN_STEP), emu_read8(BN6_TRAIN_PART),
		(int)(emu_read32(BN6_TRAIN_WAY) >> 8) / 40, emu_read8(BN6_TRAIN_TRACK), emu_read8(BN6_TRAIN_ANGRY), (int)emu_read32(BN6_TRAIN_CHARGE), emu_read8(BN6_TRAIN_FULL_HELD),
		(flags & BN6_TRAIN_RAMS) != 0, arrived());
}
