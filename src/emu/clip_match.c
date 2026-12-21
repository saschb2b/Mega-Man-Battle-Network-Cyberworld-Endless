/* The opening lineup and one of the player's own battle frames.
 * Keep just this much through deletion, cancellation and another save. */
#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include "clip_card.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "data.h"
#include "emu.h"
#include "stereo.h"
#include "voxel_scene.h"

/* Take the roster once, when objects have spawned. A deletion can be
 * saved long after the battle and even the run are gone. */
static void add_foe(ClipMatch *m, int id) {
	char name[32] = {0};
	enemy_name(id, name, sizeof name);
	if (!name[0]) strcpy(name, id > 255 ? "Navi" : "Virus");
	for (char *p = name; *p; ++p) *p = (char)toupper((unsigned char)*p);
	for (int i = 0; i < m->names; ++i) {
		if (!strcmp(m->foe[i].name, name)) {
			++m->foe[i].count;
			return;
		}
	}
	int i = m->names++;
	strcpy(m->foe[i].name, name);
	m->foe[i].count = 1;
}

static void read_roster(ClipMatch *m) {
	for (unsigned i = 0; i < BN6_T1_COUNT; ++i) {
		uint32_t o = BN6_T1_OBJECTS + i * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || !emu_read16(o + BN6_T1_HP)) continue;
		int side = emu_read8(o + BN6_T1_ALLIANCE);
		if (side > 1 || (side && m->foes == MAX_FOES) || (!side && m->x[0])) continue;
		if (side) add_foe(m, emu_read16(o + BN6_T1_NAME_ID));
		int k = side ? ++m->foes : 0;
		m->x[k] = 40*emu_read8(o + BN6_T1_PANEL_X) - 20;
		m->y[k] = 24*emu_read8(o + BN6_T1_PANEL_Y) + 60;
	}
}

/* Match by the feet on the six-by-three field. Ignore a chip stack
 * high above its owner. Opponents can start on either side. */
static int nearest(const ClipMatch *m, StereoBox b) {
	int best = -1, distance = 10000;
	for (int k = 0; k <= m->foes; ++k) {
		int dx = (b.x0 + b.x1)/2 - m->x[k];
		int dy = (b.ground ? b.ground : b.y1) - m->y[k];
		int d = dx*dx + dy*dy;
		if (d < distance) { best = k; distance = d; }
	}
	if (!best && b.y1 < m->y[0]-32 && b.y1-b.y0 <= 32) return 0;
	return best + 1;
}

/* The stereo compositor already knows which pixels are standing bodies,
 * including parts that cross the centre line. Keep the whole picture and
 * assign each body to its side, leaving HP plates and HUD on the floor. */
static bool keep_picture(ClipShot *shot, const ClipMatch *m) {
	uint8_t io[0x60];
	GbaVideo video = {
		.vram = emu_memory(0x06000000u, 0x18000),
		.oam = emu_memory(0x07000000u, 0x400), .io = io,
	};
	if (!video.vram || !video.oam) return false;
	emu_read_bytes(0x04000000u, io, sizeof io);
	StereoFlat flat;
	StereoBodies bodies;
	StereoObjects objects;
	stereo_analyze(&video, voxel_scene_hud_rows(VOXEL_SCENE_BATTLE), &flat, shot->mask, &bodies, &objects);
	if (flat.whole) return false;
	uint8_t side[256] = {0};
	for (int i = 0; i < bodies.n; ++i) {
		StereoBox b = bodies.box[i];
		side[bodies.mark[i]] = (uint8_t)nearest(m, b);
	}
	for (int i = 0; i <= m->foes; ++i) shot->area[i] = (ClipArea){ EMU_W, EMU_H, 0, 0 };
	for (int i = 0; i < EMU_W*EMU_H; ++i) {
		uint8_t team = side[shot->mask[i]];
		shot->mask[i] = team;
		if (!team) continue;
		ClipArea *a = &shot->area[team-1];
		int x = i%EMU_W, y = i/EMU_W;
		if (x < a->x0) a->x0 = x;
		if (y < a->y0) a->y0 = y;
		if (x >= a->x1) a->x1 = x+1;
		if (y >= a->y1) a->y1 = y+1;
	}
	if (!shot->area[0].x1) return false;
	for (int i = 1; i <= m->foes; ++i)
		if (!shot->area[i].x1 && m->tries < 6) return false;
	memcpy(shot->pixels, emu_video(), sizeof shot->pixels);
	return true;
}

/* The first fight phase can still be transforming. The start of the
 * clock gives us the form that actually takes the first turn. */
void clip_match_read(ClipMatch *m, int phase) {
	bool fight = phase == BN6_PHASE_FIGHT;
	if (!m->foes && (phase == BN6_PHASE_CUSTOM || fight)) read_roster(m);
	if (!fight || !m->foes || m->shot || m->tries >= 6) return;
	if (!emu_read32(BN6_BATTLE_TIMER)) return;
	++m->tries;
	ClipShot *shot = malloc(sizeof *shot);
	if (shot && keep_picture(shot, m)) m->shot = shot;
	else free(shot);
}
#endif
