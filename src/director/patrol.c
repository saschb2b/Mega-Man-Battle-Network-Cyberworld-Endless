/* GutsMan brings lost Navis back up. The patrol lives over the layer
 * like an echo, with no object, wall or script in its save. */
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
#include "lab_battle.h"
#include "liberation_field.h"
#include "netmap.h"
#include "npc.h"
#include "patrol_crew.h"
#include "patrol_floor.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

#define F friendship
#define CLUB F.project[FRIEND_GUTS]
static Patrol p;

bool patrol_starting(void) { return p.scene == LINKING; }

static bool available(void) {
	return p.scene == WAITING || p.scene == BEND || p.scene == ESCORT || p.scene == ON_DUTY || p.scene == TRAPPED;
}

bool patrol_panel(int *x, int *y) {
	if (!available()) return false;
	*x = p.gx;
	*y = p.gy;
	return true;
}

void patrol_beside(int *x, int *y) {
	enum { BESIDE = 30 };
	SDL_Point he = p.spot[LEAD];
	int dx = *x - he.x, dy = *y - he.y;
	bool across = abs(dx) > abs(dy);
	*x = he.x + (across ? dx < 0 ? -BESIDE : BESIDE : 0);
	*y = he.y + (across ? 0 : dy < 0 ? -BESIDE : BESIDE);
}

/* On the lip of the arrival platform, out of the way of through
 * traffic. Leave the sides of each service and its talk probe clear. */
bool patrol_vacant(int x, int y, int near) {
	if (x < 1 || y < 1 || x >= MAP_W - 1 || y >= MAP_H - 1 || layer.cell[y][x] != C_PATH) return false;
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		if (o->type == OBJ_WARP_IN) continue;
		int dx = (int)o->x - x, dy = (int)o->y - y;
		if (dx * dx + dy * dy <= near) return false;
	}
	for (int i = 0; i < layer.nprops; ++i)
		if (abs(layer.props[i].x - x) + abs(layer.props[i].y - y) <= 1) return false;
	for (int i = 0; i < layer.nblocks; ++i)
		if (abs(layer.block[i].x - x) + abs(layer.block[i].y - y) <= 1) return false;
	return true;
}

bool patrol_passable(const Patrol *q, int level) { return patrol_floor_ways(q->spot, q->people, q->in, level); }

/* A step apart on their panel, the one toward the way in nearer. */
static void pair_up(int x, int y) {
	int wx, wy;
	netmap_world(x, y, &wx, &wy);
	p.gx = x;
	p.gy = y;
	p.sign = wx + wy < D.start_x + D.start_y ? -1 : 1;
	p.z = layer.level[y][x] ? netmap_rise() : 0;
	p.people = p.who == FRIEND_ROLL || p.scene == BEND ? 1 : 2;
	int a = p.people == 1 ? 0 : 6 * p.sign, b = p.people == 1 ? 0 : 3;
	p.spot[LEAD] = (SDL_Point){ wx - a - b, wy - a + b };
	p.spot[GUEST] = (SDL_Point){ wx + a + b, wy + a - b };
}

/* Two panels to one side of the way in, or -1 */
static int meeting_score(int x, int y, int sx, int sy) {
	if (!patrol_vacant(x, y, 4) || layer.level[y][x] != layer.level[sy][sx]) return -1;
	int u = x - sx - y + sy, v = x - sx + y - sy;
	if (abs(u) < 1 || abs(u) > 3 || abs(v) > 3 || (!v && abs(u) < 2)) return -1;
	pair_up(x, y);
	if (!patrol_passable(&p, layer.level[y][x])) return -1;
	return 4 * abs(abs(u) - 2) + abs(v + 1) + (abs(u) == 1 ? 8 : 0);
}

static bool meeting_place(void) {
	int sx, sy, x0 = 0, y0 = 0, best = -1;
	if (!netmap_panel(D.start_x, D.start_y, &sx, &sy)) return false;
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *r = &layer.rooms[i];
		if (sx < r->x || sy < r->y || sx >= r->x + r->w || sy >= r->y + r->h) continue;
		for (int y = r->y; y < r->y + r->h; ++y)
			for (int x = r->x; x < r->x + r->w; ++x) {
				int score = meeting_score(x, y, sx, sy);
				if (score < 0 || (best >= 0 && score >= best)) continue;
				x0 = x;
				y0 = y;
				best = score;
			}
	}
	if (best < 0) return false;
	pair_up(x0, y0);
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

/* On the first floors of the third and sixth acts, once the club has
 * practiced. Before the reunion GutsMan is there by himself, after it
 * he is with us. Where nobody can be cornered he has found the lost
 * Navi in time and only brings him by. */
static void trip_down(void) {
	if (CLUB < CLUB_FRONT) return;
	bool linked = CLUB >= CLUB_HOME;
	if (patrol_rescue_begin(&p)) p.scene = linked ? ARRIVING : TRAPPED;
	else if (linked && meeting_place()) {
		p.story = (int)(run.seed % PATROL_PASSENGERS) + run.depth / CYCLE_LAYERS * 2 + (run.depth > 9);
		p.scene = ARRIVING;
	}
}

/* BN6 walks him off the pad, the way he faces. */
static SDL_Point arrival(void) {
	enum { PACE = 20 };
	int x, y;
	npc_probe(D.start_face, &x, &y);
	return (SDL_Point){ D.start_x + PACE * ((x > 0) - (x < 0)), D.start_y + PACE * ((y > 0) - (y < 0)) };
}

void patrol_begin(void) {
	patrol_rescue_left(&p);
	p = (Patrol){ .seed = run.seed, .depth = run.depth, .who = -1, .in = arrival() };
	if (!friends_enabled() || profile_run_seeded() || dive_battles() || run.side_kind != LAYER_NORMAL ||
	    layer.dark || D.objs.script_of[OBJ_DUEL] >= 0) return;
	int floor = (run.depth - 1) % CYCLE_LAYERS + 1;
	p.who = layer.boss_layer ? -1 : on_duty(floor);
	if (p.who >= 0) {
		if (meeting_place()) p.scene = ON_DUTY;
		return;
	}
	if (F.close[FRIEND_GUTS] != 4) return;
	if (!layer.boss_layer && (floor == 7 || floor == 16)) { trip_down(); return; }
	if (CLUB >= CLUB_HOME || layer.boss_layer != (CLUB >= CLUB_FRONT)) return;
	p.scene = layer.boss_layer ? BEND : WAITING;
	if (!meeting_place()) p.scene = GONE;
}

void patrol_resume(void) { if (p.rescue) patrol_rescue_resume(&p); }

/* Somebody in front of MegaMan, the nearest of them. An A still meant
 * for the arrival asks nobody: he has moved, turned or stood there a
 * moment without one. */
static bool in_reach(void) {
	enum { REACH = 36, STOOD = 40 };   /* a panel and a step, and how long */
	int x = bn6_player_x(), y = bn6_player_y(), face = emu_read8(BN6_PLAYER_FACING) & 7, vx, vy, best = REACH * REACH + 1;
	if (p.age < STOOD && abs(p.in.x - x) + abs(p.in.y - y) < 4 && face == (D.start_face & 7)) return false;
	if (abs(p.z - bn6_player_z()) > 4) return false;
	npc_probe(face, &vx, &vy);
	for (int i = 0; i < p.people; ++i) {
		int dx = p.spot[i].x - x, dy = p.spot[i].y - y, d = dx * dx + dy * dy, dot = dx * vx + dy * vy;
		if (d >= best || dot <= 0 || 2 * dot * dot < d * (vx * vx + vy * vy)) continue;
		best = d;
		p.close = i;
	}
	return best <= REACH * REACH;
}

bool patrol_ask(const char *line, int face, int asker, const char *const *option, int n, const char *const *reply) {
	static TextArchive t;
	const int script[] = { 1, 2, 3 };
	ta_begin(&t);
	ta_script(&t);
	bool first = true;
	ta_pages(&t, line, face, &first);
	ta_mugshot(&t, asker);
	ta_clear(&t);
	ta_options(&t, option, n);
	ta_choose(&t, script, n, 3);
	for (int i = 0; i < 3; ++i) {
		ta_script(&t);
		if (reply && i < 2) ta_pages(&t, reply[i], face, &first);
		if (i < 2) ta_flag_set(&t, FRIEND_FLAG + i);
		ta_end(&t);
	}
	if (t.full || !talk_archive(&t, 0)) return false;
	flag_clear(FRIEND_FLAG);
	flag_clear(FRIEND_FLAG + 1);
	p.scene = reply ? DUTY_CHAT : PICK_END;
	p.tried = true;
	return true;
}

static bool check_in(void) {
	const FriendDuty *job = &friend_duty[p.who];
	int stage = F.project[p.who];
	if (stage < DUTY_CHOICE) return patrol_ask(job->question, friend_face(p.who), FACE_MEGAMAN, job->option, 2, job->reply);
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
	if (!p.near && available()) p.age = 0;
	if (!p.near || !p.visible || D.map_shown || lab_battle_on()) return false;
	static const char *const flank[] = { "Front  Mettaurs", "Back   Gunners", "Sit this out" };
	if (p.scene == ON_DUTY) return check_in();
	if (p.scene == TRAPPED) return patrol_rescue_ask(&p);
	if (p.scene == WAITING) return patrol_ask(patrol_invite(p.tried), FACE_NAVI, FACE_GUTS, flank, 3, NULL);
	if (p.scene == ESCORT) {
		if (!talk_start(patrol_passenger(p.story), patrol_passenger_face(p.story))) return false;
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
	p.scene = p.rescue ? TRAPPED : WAITING;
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
	if (p.rescue) { patrol_rescue_fight(&p); return; }
	Encounter e = exercise(p.side);
	if (e.nfoes != 3 || e.foes[0].id < 0 || e.foes[1].id < 0) { p.scene = WAITING; return; }
	p.foe = e.foes[1].id;
	p.hammer = p.side ? 1 : -1;
	p.swung = p.seen = p.hit = false;
	p.swing = 0;
	p.scene = EXERCISE;
	lab_battle_dive(&e);
}

/* Only the virus on GutsMan's own side. BN6 handles its deletion and
 * the rest of the battle. */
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

bool patrol_fighting(void) { return p.scene == BATTLE; }

void patrol_over(bool won) { patrol_rescue_over(&p, won); }

/* Deleted beside GutsMan. He gets the others home. */
void patrol_lost(void) {
	if (!patrol_fighting()) return;
	p.scene = GONE;
	F.rescued = F.news = SENT_BACK;
	friends_save();
}

/* The hammer swings in the drill and in the real thing. */
static bool side_by_side(void) { return p.scene == EXERCISE ? D.lab : p.scene == BATTLE && D.challenge; }

void patrol_battle_frame(void) {
	if (!side_by_side() || emu_read8(BN6_GAMESTATE) != BN6_SUB_BATTLE) return;
	if (!p.seen && emu_read8(BN6_CUSTOM_SCREEN) == BN6_CUSTOM_OPENING) {
		p.seen = true;
		/* Start back to back. L/R remain the game's own turn. */
		if (p.hammer > 0) face_rear();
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

/* Everybody's feet on the picture. MegaMan goes round whoever stands. */
static void locate(void) {
	patrol_floor_frame(256 * p.come / COME_TICKS);
	p.me = patrol_floor_megaman();
	for (int i = 0; i < p.people; ++i) p.at[i] = patrol_floor_at(p.spot[i], p.z);
	patrol_floor_stand(p.spot, p.people, p.z, p.scene != SIGN_OFF && p.scene != LEAVING);
	p.aim = p.scene == PICK_END && p.rescue ? talk_cursor() : -1;
	p.near = false;
	p.visible = true;
}

/* A battle begins, and the map breaks up with everybody on it. The
 * drill's first frame is still the map's. */
void patrol_dissolve(void) {
	if (!p.scene || !p.visible) return;
	p.visible = on_map() || emu_read8(BN6_GAMESTATE) == BN6_SUB_BATTLE_INIT;
	if (p.visible) locate();
}

/* The two viruses keep looking for a way at him, one and then the other. */
static void prowl(void) {
	for (int k = 0; k < p.people - VIRUS; ++k) {
		bool lunge = p.scene == LINKING ? p.age == 1 : (p.tick + 75 * k) % 150 == 60;
		den_motion_frame(&p.virus[k], false, lunge ? DEN_DEMO : DEN_QUIET);
	}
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
	if (p.scene == LINKING) { launch(); return; }
	p.scene = p.scene != ARRIVING ? GONE : p.rescue ? TRAPPED : ESCORT;
	p.age = 0;
}

/* Nobody is talking: on with it */
static void go_on(void) {
	switch (p.scene) {
	case PICK_END: split_up(); break;
	case DUTY_CHAT: sign_off(); break;
	case SIGN_OFF:
		if (!p.age) audio_sfx(SFX_WARP);
		if (++p.age > 30) p.scene = GONE;
		break;
	case EXERCISE: finish(); break;
	case COUNTING:
		p.scene = p.won ? LEAVING : WAITING;
		p.age = 0;
		break;
	case JOINING: case LEAVING: case ARRIVING: case LINKING: transfer(); break;
	default: if (p.scene >= FREED) patrol_rescue_frame(&p);
	}
}

void patrol_update(void) {
	pet_patrol_read();
	if (!p.scene) return;
	p.visible = false;
	if (!on_map() || D.warping || D.in_battle || emu_read8(BN6_WARP_PENDING)) return;
	/* The rift to the last run opens beside MegaMan. One lost Navi at a time. */
	if (echo_calls()) { p.come = COME_TICKS; return; }
	if (p.come && p.come-- == COME_TICKS) audio_sfx(SFX_MATERIALIZE);
	locate();
	p.tick = (p.tick + 1) % 28800;
	prowl();
	if (D.area_card || cinema_busy() || emu_read8(BN6_FADE_ACTIVE) == 1) return;
	if ((p.scene == COUNTING || available()) && p.age < 120) ++p.age;
	if (p.come || talk_busy() || emu_read8(BN6_CHATBOX)) return;
	p.near = available() && in_reach();
	go_on();
}

void director_draw_patrol(void) {
	if (side_by_side() && p.seen && p.swing && p.swing < HAMMER_END)
		patrol_hammer_draw(&p);
	else if (p.scene && p.visible && director_on_layer() && !D.warping && !D.map_shown)
		patrol_crew_draw(&p);
}

void patrol_describe(FILE *f) {
	if (!p.scene && !p.rescue) return;
	static const char *const title[] = { "gone", "waiting", "pick", "fight", "count", "bend", "together", "escort", "leaving", "linking", "arriving",
		"duty", "conversation", "departing", "trapped", "battle", "freed", "thanks", "reward" };
	fprintf(f, "patrol %s at %d %d side %d club %u\n", title[p.scene], p.spot[LEAD].x, p.spot[LEAD].y, p.side, CLUB);
	patrol_rescue_describe(&p, f);
	if (p.who >= 0) fprintf(f, "duty %s project %u\n", friend_name(p.who), F.project[p.who]);
	if (p.scene == JOINING || p.scene == LINKING || p.scene == ARRIVING || p.scene == LEAVING)
		fprintf(f, "transfer %d\n", p.age);
	if (side_by_side())
		fprintf(f, "patrolface %s\n", emu_read8(BN6_T1_OBJECTS + BN6_T1_FLIP) ? "left" : "right");
	if (p.scene == ESCORT || p.scene == LEAVING || p.rescue) fprintf(f, "passenger %d\n", p.story % PATROL_PASSENGERS);
	if (p.scene == EXERCISE || p.scene == BATTLE || p.scene == COUNTING)
		fprintf(f, "hammer %s target %d tick %d\n", p.hit ? "hit" : p.swung ? "clear" : "ready", p.foe, p.swing);
}
