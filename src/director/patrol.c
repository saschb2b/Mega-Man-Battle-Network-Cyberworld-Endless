/* GutsMan brings lost Navis back up. The exercise lives over the
 * layer like an echo, with no object, wall or script in its save. */
#include "patrol.h"

#include <stdlib.h>
#include "bn6_fields.h"
#include "audio.h"
#include "cinema.h"
#include "data.h"
#include "director.h"
#include "director_state.h"
#include "flags.h"
#include "friend_words.h"
#include "friends.h"
#include "pet_text.h"
#include "gba_tiles.h"
#include "lab_battle.h"
#include "liberation_field.h"
#include "netmap.h"
#include "npc.h"
#include "patrol_crew.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

#define F friendship
#define CLUB F.project[FRIEND_GUTS]
static Patrol p;

bool patrol_starting(void) { return p.scene == LINKING; }

static bool available(void) {
	return p.scene == WAITING || p.scene == BEND || p.scene == ESCORT || p.scene == ON_DUTY;
}

bool patrol_panel(int *x, int *y) {
	if (!available()) return false;
	*x = p.gx;
	*y = p.gy;
	return true;
}

/* On the lip of the arrival platform, out of the way of through
 * traffic. Leave the sides of each service and its talk probe clear. */
static bool vacant(int x, int y) {
	if (x < 1 || y < 1 || x >= MAP_W - 1 || y >= MAP_H - 1 || layer.cell[y][x] != C_PATH) return false;
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		if (o->type == OBJ_WARP_IN) continue;
		int dx = (int)o->x - x, dy = (int)o->y - y;
		if (dx * dx + dy * dy <= 4) return false;
	}
	for (int i = 0; i < layer.nprops; ++i)
		if (abs(layer.props[i].x - x) + abs(layer.props[i].y - y) <= 1) return false;
	for (int i = 0; i < layer.nblocks; ++i)
		if (abs(layer.block[i].x - x) + abs(layer.block[i].y - y) <= 1) return false;
	return true;
}

static bool meeting_place(void) {
	int sx, sy;
	if (!netmap_panel(D.start_x, D.start_y, &sx, &sy)) return false;
	int best = 9999;
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *r = &layer.rooms[i];
		if (sx < r->x || sy < r->y || sx >= r->x + r->w || sy >= r->y + r->h) continue;
		for (int y = r->y; y < r->y + r->h; ++y)
			for (int x = r->x; x < r->x + r->w; ++x) {
				if (!vacant(x, y) || layer.level[y][x] != layer.level[sy][sx]) continue;
				int u = x - sx - y + sy, v = x - sx + y - sy;
				if (abs(u) < 1 || abs(u) > 3 || abs(v) > 3 || (!v && abs(u) < 2)) continue;
				int score = 4 * abs(abs(u) - 2) + abs(v + 1) + (abs(u) == 1 ? 8 : 0);
				if (score >= best) continue;
				p.gx = x;
				p.gy = y;
				best = score;
			}
	}
	if (best == 9999) return false;
	netmap_world(p.gx, p.gy, &p.wx, &p.wy);
	p.sign = p.wx + p.wy < D.start_x + D.start_y ? -1 : 1;
	p.z = layer.level[p.gy][p.gx] ? netmap_rise() : 0;
	return true;
}

/* One shift per entrance. Keep the two halves on separate floors
 * so a reload can never turn an answer into a reunion. Leave the
 * second floor of each act to ProtoMan and 7 and 16 to GutsMan. */
static int on_duty(int floor) {
	static const int shifts[][2] = { { FRIEND_ROLL, FRIEND_MICK }, { FRIEND_GLIDE, FRIEND_TAB } };
	if (floor != 1 && floor != 4 && floor != 10 && floor != 13) return -1;
	const int *pair = shifts[floor == 4 || floor == 13];
	/* Stable on CONTINUE. On another dive or cycle the other pair
	 * can take the first shift even if we walked past this one. */
	int first = (int)((run.seed + run.depth / CYCLE_LAYERS) % 2);
	int next = -1;
	for (int i = 0; i < 2; ++i) {
		int who = pair[first ^ i];
		if (!friend_known(who) || F.close[who] != 4) continue;
		int stage = F.project[who];
		if (floor < 10) {
			if (stage < DUTY_CHOICE) return who;
			if (stage < DUTY_REUNION) return -1;
		} else {
			if (stage >= DUTY_CHOICE && stage < DUTY_REUNION) return who;
			if (stage >= DUTY_CAFE && next < 0) next = who;
		}
	}
	return next;
}

void patrol_begin(void) {
	p = (Patrol){ 0 };
	if (!friends_enabled() || profile_run_seeded() || dive_battles() || run.side_kind != LAYER_NORMAL ||
	    layer.dark || D.objs.script_of[OBJ_DUEL] >= 0) return;
	int floor = (run.depth - 1) % CYCLE_LAYERS + 1;
	p.who = layer.boss_layer ? -1 : on_duty(floor);
	if (p.who >= 0) {
		if (meeting_place()) p.scene = ON_DUTY;
		return;
	}
	if (F.close[FRIEND_GUTS] != 4) return;
	int scene = WAITING;
	if (CLUB >= CLUB_HOME) {
		/* Two short scenes on the way down, in the third and sixth
		 * acts. They play again on a new trip, with new passengers. */
		if (layer.boss_layer || (floor != 7 && floor != 16)) return;
		p.story = (int)(run.seed % 6u) + run.depth / CYCLE_LAYERS * 2 + (floor == 16);
		scene = ARRIVING;
	} else {
		if (layer.boss_layer != (CLUB >= CLUB_FRONT)) return;
		if (layer.boss_layer) scene = BEND;
	}
	if (meeting_place()) p.scene = scene;
}

static bool in_reach(void) {
	int dx = p.wx - bn6_player_x(), dy = p.wy - bn6_player_y();
	if (abs(D.start_x - bn6_player_x()) + abs(D.start_y - bn6_player_y()) < 4) return false;
	if (abs(p.z - bn6_player_z()) > 4 || abs(dx) > 33 || abs(dy) > 33) return false;
	int x, y;
	if (!netmap_panel(bn6_player_x(), bn6_player_y(), &x, &y) ||
	    abs(x - p.gx) + abs(y - p.gy) > 1) return false;
	int vx, vy;
	npc_probe(emu_read8(BN6_PLAYER_FACING) & 7, &vx, &vy);
	return dx * vx + dy * vy >= 0 && dx * dx + dy * dy <= 33 * 33;
}

static bool offer(const FriendDuty *job) {
	static TextArchive t;
	static const char *const options[] = { "Front  Mettaurs", "Back   Gunners", "Sit this out" };
	const int script[] = { 1, 2, 3 };
	int face = job ? friend_face(p.who) : FACE_NAVI;
	ta_begin(&t);
	ta_script(&t);
	bool first = true;
	ta_pages(&t, job ? job->question : patrol_invite(p.tried), face, &first);
	ta_mugshot(&t, job ? FACE_MEGAMAN : FACE_GUTS);
	ta_clear(&t);
	ta_options(&t, job ? job->option : options, job ? 2 : 3);
	ta_choose(&t, script, job ? 2 : 3, 3);
	for (int i = 0; i < 3; ++i) {
		ta_script(&t);
		if (job && i < 2) ta_pages(&t, job->reply[i], face, &first);
		if (i < 2) ta_flag_set(&t, FRIEND_FLAG + i);
		ta_end(&t);
	}
	if (t.full || !talk_archive(&t, 0)) return false;
	flag_clear(FRIEND_FLAG);
	flag_clear(FRIEND_FLAG + 1);
	p.scene = job ? DUTY_CHAT : PICK_END;
	p.tried = true;
	return true;
}

static bool check_in(void) {
	const FriendDuty *job = &friend_duty[p.who];
	int stage = F.project[p.who];
	if (stage < DUTY_CHOICE) return offer(job);
	int reply = (stage - DUTY_CHOICE) % 2;
	const char *line = stage < DUTY_REUNION ? job->reunion[reply] : job->later[reply];
	if (!talk_start(line, friend_face(p.who))) return false;
	p.scene = DUTY_CHAT;
	return true;
}

static void sign_off(void) {
	uint8_t *stage = &F.project[p.who];
	if (*stage < DUTY_CHOICE) {
		int reply = flag_get(FRIEND_FLAG) ? 0 : flag_get(FRIEND_FLAG + 1) ? 1 : -1;
		if (reply < 0) { p.scene = ON_DUTY; return; }
		flag_clear(FRIEND_FLAG + reply);
		*stage = (uint8_t)(DUTY_CHOICE + reply);
		friends_save();
	} else if (*stage < DUTY_REUNION) {
		*stage += DUTY_REUNION - DUTY_CHOICE;
		friends_save();
	}
	p.scene = SIGN_OFF;
	p.age = 0;
}

bool patrol_action(void) {
	if (!available() || !p.visible || !in_reach() ||
	    emu_read8(BN6_WARP_PENDING) || D.map_shown || D.area_card || lab_battle_on()) return false;
	if (p.scene == ON_DUTY) return check_in();
	if (p.scene == WAITING) return offer(NULL);
	if (p.scene == ESCORT) {
		if (!talk_start(patrol_passenger(p.story), FACE_NAVI)) return false;
		p.age = 0;
		p.scene = LEAVING;
		return true;
	}
	if (!talk_start(patrol_waits(), FACE_GUTS)) return false;
	p.scene = JOINING;
	p.age = 0;
	CLUB += CLUB_HOME - CLUB_FRONT;
	friends_save();
	return true;
}

/* Let Liberation place the partners between two flanks. The second
 * foe goes to GutsMan. Mirror the whole field for a rear guard. */
static Encounter exercise(int side) {
	Encounter e = { .biome = run.biome, .nfoes = 3 };
	int mine = side ? JUNIOR_GUNNER : JUNIOR_MET;
	int his = side ? JUNIOR_MET : JUNIOR_GUNNER;
	e.foes[0] = (Foe){ FOE_VIRUS, mine, 0, 4, side ? 0 : 1, enemy_id(0, mine, 0) };
	e.foes[1] = (Foe){ FOE_VIRUS, his, 0, 5, 1, enemy_id(0, his, 0) };
	e.foes[2] = (Foe){ FOE_VIRUS, mine, 0, 5, side ? 2 : 1, enemy_id(0, mine, 0) };
	lib_field_apply(&e, BN6_SIDES_SURROUNDED);
	if (side)
		for (int i = 0; i < e.nfoes; ++i) e.foes[i].col = 5 - e.foes[i].col;
	else ++e.player; /* leave column three for the hammer */
	return e;
}

static void split_up(void) {
	p.scene = WAITING;
	for (int side = 0; side < 2; ++side) {
		if (!flag_get(FRIEND_FLAG + side)) continue;
		flag_clear(FRIEND_FLAG + side);
		p.age = 0;
		p.side = side;
		p.scene = LINKING;
		audio_sfx(SFX_WARP);
		return;
	}
}

static void launch(void) {
	Encounter e = exercise(p.side);
	if (e.nfoes != 3 || e.foes[0].id < 0 || e.foes[1].id < 0) { p.scene = WAITING; return; }
	p.foe = e.foes[1].id;
	p.swung = p.seen = p.hit = false;
	p.swing = 0;
	p.scene = EXERCISE;
	p.visible = false;
	lab_battle_dive(&e);
}

/* Only the exercise's own opposite virus, on the practice snapshot.
 * BN6 handles its deletion and the rest of the battle. */
static void impact(void) {
	p.swung = true;
	audio_sfx(SFX_SHOCKWAVE);
	for (uint32_t i = 0; i < BN6_T1_COUNT; ++i) {
		uint32_t o = BN6_T1_OBJECTS + i * BN6_T1_SIZE;
		if (!(emu_read8(o + BN6_T1_IN_PLAY) & 1) || emu_read8(o + BN6_T1_ALLIANCE) != 1 ||
		    emu_read16(o + BN6_T1_NAME_ID) != p.foe || !emu_read16(o + BN6_T1_HP)) continue;
		uint16_t zero = 0;
		emu_write(o + BN6_T1_HP, &zero, sizeof zero);
		p.hit = true;
		break;
	}
}

/* DirectionFlip controls targeting. Set the already loaded sprite
 * to match it, the two writes in Gregar's sprite_setFlip. */
static void face_rear(void) {
	uint32_t me = BN6_T1_OBJECTS;
	uint32_t offset = emu_read8(me + BN6_OBJ_SPRITE_AT) & 0xF0u;
	if (!offset || offset + BN6_SPRITE_FLIP_COPY >= BN6_T1_SIZE) return;
	emu_write8(me + BN6_T1_FLIP, 1);
	uint32_t spr = me + offset;
	emu_write8(spr + BN6_SPRITE_FLIP_ATTR, emu_read8(spr + BN6_SPRITE_FLIP_ATTR) | BN6_SPRITE_FLIP_X);
	emu_write8(spr + BN6_SPRITE_FLIP_COPY, emu_read8(spr + BN6_SPRITE_FLIP_COPY) | BN6_SPRITE_FLIP_X);
}

void patrol_battle_frame(void) {
	if (p.scene != EXERCISE || !D.lab || emu_read8(BN6_GAMESTATE) != BN6_SUB_BATTLE) return;
	if (!p.seen && emu_read8(BN6_CUSTOM_SCREEN) == BN6_CUSTOM_OPENING) {
		p.seen = true;
		/* Start back to back. L/R remain the game's own turn. */
		if (p.side) face_rear();
	}
	if (!p.seen) return;
	unsigned t = emu_read32(BN6_BATTLE_TIMER);
	p.swing = t > HAMMER_END ? HAMMER_END : (int)t;
	if (!p.swung && p.swing >= HAMMER_HIT) impact();
}

static void finish(void) {
	if (lab_battle_on()) return;
	int end = lab_battle_result()->end;
	if (!talk_start(patrol_result(end, p.side), FACE_NAVI)) return;
	p.won = end == LAB_WON;
	p.scene = COUNTING;
	p.age = 0;
	if (!p.won) return;
	CLUB = (uint8_t)(CLUB_FRONT + p.side);
	friends_save();
}

static int camera(unsigned scroll, int point) {
	return point + (int)((scroll - (unsigned)point + 128u) & 255u) - 128;
}

static void locate(void) {
	uint8_t io[32];
	emu_read_bytes(0x04000000u, io, sizeof io);
	GbaBg bg = gba_bg(io, 1);
	int x = bn6_player_x(), y = bn6_player_y();
	int u = x + y, v = (y - x) / 2 - bn6_player_z();
	p.px = 120 + u - camera(bg.hofs, u);
	p.py = 80 + v - camera(bg.vofs, v);
	p.x = p.px + p.wx + p.wy - u;
	p.y = p.py + (p.wy - p.wx) / 2 - p.z - v;
	p.near = available() && in_reach();
	p.visible = true;
}

/* Only the transition into a confirmed exercise holds field input.
 * The rendezvous and the travellers leave MegaMan free to keep going. */
static void transfer(void) {
	if (++p.age == 1 && p.scene != LINKING) audio_sfx(SFX_WARP);
	if (p.scene == LEAVING) {
		if (p.age == 25) audio_sfx(SFX_WARP);
		if (p.age >= 50) p.scene = GONE;
		return;
	}
	if (p.age == 24) audio_sfx(SFX_MATERIALIZE);
	if (p.age < TRANSFER_TICKS) return;
	if (p.scene == LINKING) launch();
	else p.scene = p.scene == ARRIVING ? ESCORT : GONE;
}

void patrol_update(void) {
	pet_patrol_read();
	if (!p.scene) return;
	p.visible = false;
	if (!on_map() || D.warping || D.in_battle || D.area_card || cinema_busy() ||
	    emu_read8(BN6_WARP_PENDING) || emu_read8(BN6_FADE_ACTIVE) == 1) return;
	p.tick = (p.tick + 1) % 28800;
	if (p.scene == COUNTING && p.age < 120) ++p.age;
	locate();
	if (talk_busy() || emu_read8(BN6_CHATBOX)) return;
	if (p.scene == PICK_END) split_up();
	else if (p.scene == DUTY_CHAT) sign_off();
	else if (p.scene == SIGN_OFF) {
		if (!p.age) audio_sfx(SFX_WARP);
		if (++p.age > 30) p.scene = GONE;
	}
	else if (p.scene == EXERCISE) finish();
	else if (p.scene == COUNTING) p.scene = p.won ? GONE : WAITING;
	else if (p.scene == JOINING || p.scene == LEAVING || p.scene == ARRIVING || p.scene == LINKING) transfer();
}

void director_draw_patrol(void) {
	if (p.scene == EXERCISE && D.lab && p.seen && p.swing && p.swing < HAMMER_END)
		patrol_hammer_draw(&p);
	else if (p.scene && p.visible && director_on_layer() && !D.warping && !D.map_shown && !D.lab && on_map())
		patrol_crew_draw(&p);
}

void patrol_describe(FILE *f) {
	if (!p.scene) return;
	static const char *const title[] = { "gone", "waiting", "pick", "fight", "count", "bend", "together", "escort", "leaving", "linking", "arriving",
		"duty", "conversation", "departing" };
	fprintf(f, "patrol %s at %d %d side %d club %u\n", title[p.scene], p.wx, p.wy, p.side, CLUB);
	if (p.who >= 0) fprintf(f, "duty %s project %u\n", friend_name(p.who), F.project[p.who]);
	if (p.scene == JOINING || p.scene == LINKING || p.scene == ARRIVING || p.scene == LEAVING)
		fprintf(f, "transfer %d\n", p.age);
	if (p.scene == EXERCISE && D.lab)
		fprintf(f, "patrolface %s\n", emu_read8(BN6_T1_OBJECTS + BN6_T1_FLIP) ? "left" : "right");
	if (p.scene == ESCORT || p.scene == LEAVING) fprintf(f, "passenger %d\n", p.story % 6);
	if (p.scene == EXERCISE || p.scene == COUNTING)
		fprintf(f, "hammer %s target %d tick %d\n", p.hit ? "hit" : p.swung ? "clear" : "ready", p.foe, p.swing);
}
