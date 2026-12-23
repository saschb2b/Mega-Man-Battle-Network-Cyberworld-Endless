/* The return home is the clock. Opening the door again, loading a
 * checkpoint or repeating a game never advances a friend's plans. */
#include "director_home.h"

#include <stdio.h>
#include <stdlib.h>

#include "bn6_fields.h"
#include "cafe_game.h"
#include "cafe_radio.h"
#include "hp_map.h"
#include "director.h"
#include "director_hold.h"
#include "director_state.h"
#include "flags.h"
#include "friend_words.h"
#include "gamecall.h"
#include "lab_battle.h"
#include "lab_navis.h"
#include "lab_keeper.h"
#include "lanhp.h"
#include "pet_text.h"
#include "rivals.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

int director_dev_friends; /* --dev friends=1 walk, 2 Roll, 3 both outings, 4 patrol, 5 other jobs, 6 GutsMan's rescues,
                           * 7 Roll's job past its two meetings, 8 Glide's, 9 Mick's Navi's, 10 Tab's,
                           * 11 the same with his ideas at once */

#define F friendship

static struct {
	enum FriendScene scene;
	int who, count, names[3], round[CAFE_GAMES];
	unsigned beat;
	bool asking, mail, order;
	uint8_t washed;           /* 1 the cache flushed, 2 the hands dried */
} visit;

/* As far along as a `--dev friends=` from 4 up asks for */
static void stage_friends(void) {
	F.walk = 2;
	F.visits = FRIEND_CLUB | FRIEND_STORE;
	if (director_dev_friends != 4 && director_dev_friends != 6) {
		for (int who = 0; who < FRIEND_COUNT; ++who) {
			if (who == FRIEND_GUTS) continue;
			F.close[who] = 4;
			if (!F.habit[who]) F.habit[who] = 1;
			if (director_dev_friends > 6 && F.project[who] < DUTY_CAFE) F.project[who] = DUTY_CAFE;
		}
		return;
	}
	F.close[FRIEND_GUTS] = 4;
	if (!F.habit[FRIEND_GUTS]) F.habit[FRIEND_GUTS] = CLUB_PARTNERS;
	if (!F.club || F.club == CLUB_READ) F.club = F.habit[FRIEND_GUTS];
	if (director_dev_friends == 6 && F.project[FRIEND_GUTS] < CLUB_HOME) F.project[FRIEND_GUTS] = CLUB_HOME;
}

void director_friends_open(bool enabled) {
	friends_load(enabled);
	if (friends_enabled() && director_dev_friends >= 4 && director_dev_friends <= 11) stage_friends();
	achievements_refresh(true);
}

static bool invitation(void) {
	if (director_dev_friends || F.walk || profile.bosses) return true;
	for (int k = 1; k < RIVAL_NAVIS; ++k)
		if (rival(k)->met || rival(k)->megaman_won || rival(k)->navi_won) return true;
	return false;
}

static void clear_answers(void) {
	for (int i = 0; i <= FRIEND_SEATS; ++i) flag_clear(FRIEND_FLAG + i);
}

void home_friends_begin(bool fresh) {
	visit.asking = false;
	visit.order = false;
	for (int i = 0; i < CAFE_GAMES; ++i) visit.round[i] = 0;
	cafe_game_end();
	if (!friends_enabled()) {
		friends_prepare(false, false);
		visit.mail = false;
		return;
	}
	clear_answers();
	if (director_dev_friends >= 2 && F.walk < 2) F.walk = 2;
	if (director_dev_friends >= 3) F.visits = FRIEND_CLUB | FRIEND_STORE;
	friends_prepare(home_hour() < 3, invitation());
	visit.mail = friends_invited();
	if (F.close[FRIEND_GUTS] == 4 && !F.club) F.club = F.habit[FRIEND_GUTS];
	if (!fresh || !friend_known(FRIEND_ROLL)) return;
	F.turn = (uint8_t)((F.turn + 1) % FRIEND_COUNT);
	if (F.invited || F.told) F.seat = F.invited;
	F.told = 0;
	F.invited = 0;
	for (int i = 0; i < FRIEND_COUNT; ++i) {
		if (!friend_known(i)) continue;
		if (F.project[i] < 2) ++F.project[i];
		if (F.close[i] == 1) F.close[i] = 2;
	}
	friends_save();
}

void home_friends_restore(bool home) {
	pet_friend_restore();
	if (home && friends_invited()) clear_answers();
}

static void remember(void) {
	visit.mail = true;
	friends_save();
}

/* The four otherwise idle home flags serve either the field or a
 * question. B reaches the empty script, with no side effects. */
static bool say(enum FriendScene scene, int who, int value) {
	static TextArchive t;
	FriendTalk a = friend_words(scene, who, value);
	int n = 0;
	while (n < 3 && a.option[n]) ++n;
	if (!n && (scene != SHOW_UP || who == FRIEND_GUTS)) return talk_start(a.line, a.face);
	ta_begin(&t);
	ta_script(&t);
	bool first = true;
	if (a.line) ta_pages(&t, a.line, a.face, &first);
	if (scene == SHOW_UP) {
		ta_pages(&t, friend_duty[who].call, a.face, &first);
		ta_flag_set(&t, FRIEND_FLAG);
		ta_end(&t);
		n = 1;
	} else {
		/* After a sip Mr.Prog takes the counter back for the next order. */
		ta_mugshot(&t, scene == GAME_END && who == CAFE_BARISTA ? FACE_PROG : a.face);
		if (first) ta_open(&t);
		else ta_clear(&t);
		ta_options(&t, a.option, n);
		const int scripts[] = { 1, 2, 3 };
		ta_choose(&t, scripts, n, n + 1);
		for (int i = 0; i < n; ++i) {
			ta_script(&t);
			ta_flag_set(&t, FRIEND_FLAG + i);
			ta_end(&t);
		}
		ta_script(&t);
		ta_end(&t);
	}
	if (t.full || !talk_archive(&t, 0)) return false;
	visit.scene = scene;
	visit.who = who;
	visit.count = n;
	visit.asking = true;
	return true;
}

static void seat_menu(int page) {
	int ids[FRIEND_COUNT], n = 0;
	for (int i = 0; i < FRIEND_COUNT; ++i)
		if (friend_known(i)) ids[n++] = i;
	int start = page ? 2 : 0;
	for (int i = 0; i < 3; ++i) visit.names[i] = start + i < n ? ids[start + i] : -1;
	if (!page && n > 3) visit.names[2] = -1;
	say(BOOK, page, n);
}

/* A confidence waits until Lan follows up in person. Two friends at
 * the same address each get a turn, even if Lan visits them together. */
static void save_visit(int who) {
	F.close[who] = 4;
	if (!F.invited && (!F.seat || F.told)) F.invited = (uint8_t)(who + 1);
	remember();
}

static void show_up(int who, int plan) {
	if (who == FRIEND_GUTS) {
		F.club = F.habit[who] = (uint8_t)plan;
		save_visit(who);
	}
	say(SHOW_UP, who, F.habit[who]);
}

/* The operator was on the dive too, and has one thing to say about it. */
static bool after_dive(int who) {
	static const int face[FRIEND_COUNT] = { FACE_MAYL, FACE_DEX, FACE_YAI, FACE_MICK, FACE_CLERK };
	const char *line = friend_dive_word(who);
	if (!line || !talk_start(line, face[who])) return false;
	F.duty[who].word = 0;
	remember();
	return true;
}

static void catch_up(int group) {
	int a = group == FRIEND_CLUB ? FRIEND_GUTS : FRIEND_GLIDE;
	int b = group == FRIEND_CLUB ? FRIEND_MICK : FRIEND_TAB;
	if (F.close[a] == 3 && a == FRIEND_GUTS) say(SCHOOL_PLAN, a, 0);
	else if (F.close[a] == 3) show_up(a, 0);
	else if (F.close[b] == 3) show_up(b, 0);
	else if (!after_dive(a) && !after_dive(b)) say(OUTING_AGAIN, group, F.project[a]);
}

static void town_event(int event) {
	if (!friends_day()) return;
	if (event == FRIEND_BUS) {
		if (F.close[FRIEND_ROLL] == 3) { show_up(FRIEND_ROLL, 0); return; }
		if (after_dive(FRIEND_ROLL)) return;
		if (!F.walk) { F.walk = 1; remember(); }
		say(HELLO, 0, F.walk);
	} else if (event == FRIEND_BIRD) {
		if (!F.walk) say(AT_BIRD, 0, 0);
		else if (F.walk == 1) say(WALK, 0, 0);
		else if (F.visits != 3) say(PLANS, 0, F.visits ? 3 - F.visits : F.walk - 1);
		else if (!F.party) say(BOTH, 0, 0);
		else say(GROUP, 0, F.turn);
	} else {
		int group = event == FRIEND_SCHOOL ? FRIEND_CLUB : FRIEND_STORE;
		if (F.walk < 2 || (!F.visits && group != F.walk - 1)) say(WRONG_TURN, group, F.walk);
		else if (!(F.visits & group)) {
			F.visits |= (uint8_t)group;
			remember();
			if (!friends_furnish()) fprintf(stderr, "NetCafe: could not seat the new guests\n");
			say(OUTING, group, F.visits);
		} else catch_up(group);
	}
}

static void meet(int who) {
	if (!friend_known(who)) return;
	bool saved = F.seat == who + 1 && !F.told;
	if (saved) { F.told = 1; remember(); }
	if (F.shared == who + 1 && F.answer) {
		int answer = F.answer;
		F.answer = F.shared = F.follow = 0;
		remember();
		say(FOLLOW, who, answer);
		return;
	}
	say(GREET, who, saved);
}

static void habit(int who, int pick) {
	F.habit[who] = (uint8_t)(pick + 1);
	if (!F.first[who]) F.first[who] = F.habit[who];
	if (!F.close[who]) F.close[who] = 1;
	remember();
	say(USUAL, who, pick);
}

static void chat(int who) {
	if (!F.habit[who]) say(FIRST_GAME, who, 0);
	else if (F.close[who] == 2) say(TRUST, who, 0);
	else if (who == FRIEND_ROLL && F.habit[who] == 2 && F.close[who] != 3) say(RADIO, who, 0);
	else say(QUIET, who, F.close[who]);
}

/* Play always belongs to the guest at this table. A replay stays
 * with the same partner. Neither results nor retries change a habit. */
static void game_pick(int pick) {
	if (visit.scene != PLAY && visit.scene != GAME_END) return;
	if (visit.scene == PLAY && visit.who == FRIEND_TAB && pick == 1) {
		say(PLAY, CAFE_CONVERTER, 0);
		return;
	}
	if (pick) return;
	unsigned beat = emu_read16(BN6_FRAME_COUNT);
	if (visit.who == CAFE_BARISTA) {
		visit.beat = beat;
		visit.order = say(TAKE_ORDER, visit.round[CAFE_BARISTA], (int)beat);
		return;
	}
	cafe_game_start(visit.who, visit.round[visit.who]++, beat);
}

/* Offer only the exact copy the keeper could put on a panel today.
 * Use the Lab's one-off snapshot without touching a saved set. */
static bool practice(bool start) {
	int foe = F.lost, v = F.version;
	if (!lab_there() || !foe || v >= 8 || !(lab_navi_versions(foe, false) & (1u << v))) return false;
	Encounter e;
	if (!lab_navi_encounter(foe, v, 4, 1, &e)) return false;
	if (start) {
		lab_battle_panels(NULL);
		lab_battle_ask(&e, -1);
	}
	return true;
}

static void company(int who, int pick) {
	if (pick || !F.lost || F.visits != 3 || !F.party) { say(PRACTISE, who, 0); return; }
	F.shared = (uint8_t)(who + 1);
	F.follow = F.lost;
	F.answer = 0;
	remember();
	say(PRACTISE, who, practice(false));
}

static void at_counter(int pick) {
	if (visit.scene == BOOK) {
		if (visit.names[pick] < 0) {
			if (pick == 2) seat_menu(1);
			return;
		}
		F.invited = (uint8_t)(visit.names[pick] + 1);
		remember();
		say(RESERVED, visit.names[pick], 0);
	} else if (visit.scene == COUNTER) {
		if (!pick) say(BREAK_MENU, 0, 0);
		else if (pick == 1) seat_menu(0);
		else say(PLAY, CAFE_BARISTA, 0);
	} else if (!pick) {
		bool usual = F.coffee;
		if (!usual) { F.coffee = 1; remember(); }
		say(DRINK, 0, usual);
	} else say(CATCH_UP, 0, F.turn);
}

static void change_plans(int who, int pick) {
	if (!pick) say(FIRST_GAME, who, 0);
	else if (pick == 1) {
		F.invited = (uint8_t)(who + 1);
		remember();
		say(RESERVED, who, 0);
	} else say(HELP, who, 0);
}

static void answer(int pick) {
	int who = visit.who;
	switch (visit.scene) {
	case WALK:
		if (!lanhp_open_cafe()) return;
		F.walk = (uint8_t)(pick + 2);
		remember();
		if (!friends_furnish()) fprintf(stderr, "NetCafe: could not seat Roll\n");
		say(PLANS, 0, pick + 1);
		break;
	case SCHOOL_PLAN: show_up(who, pick + 1); break;
	case SHOW_UP: save_visit(who); break;
	case BOTH:
		if (!pick) { F.party = 1; remember(); say(GROUP, 0, 0); }
		break;
	case COUNTER:
	case BREAK_MENU:
	case BOOK: at_counter(pick); break;
	case GREET:
		if (!pick) chat(who);
		else if (pick == 1) say(PLAY, who, 0);
		else say(CHANGE, who, 0);
		break;
	case FIRST_GAME: habit(who, pick); break;
	case RADIO:
		if (!pick) cafe_radio_open();
		else say(QUIET, who, F.close[who]);
		break;
	case CHANGE: change_plans(who, pick); break;
	case TRUST:
		if (!pick) {
			F.close[who] = 3;
			remember();
			say(THANKS, who, 0);
		} else say(QUIET, who, 1);
		break;
	case HELP:
		company(who, pick);
		break;
	case PRACTISE:
		if (pick || !practice(true)) say(PRACTISE, who, 0);
		break;
	default: game_pick(pick); break;
	}
}

static bool free_field(void) {
	return on_map() && !talk_busy() && !emu_read8(BN6_CHATBOX) &&
		!emu_read8(BN6_WARP_PENDING) && !bn6_held() && !talk_refused();
}

static bool through_door(bool wash) {
	if (!hp_map_cafe(wash)) return false;
	emu_warp_link(LANHP_WASH_WARP);
	return true;
}

static void letters(void) {
	if (visit.mail) {
		visit.mail = false;
		pet_friend_refresh();
	}
	if (F.close[FRIEND_GUTS] == 4) pet_patrol_read();
	if (F.close[FRIEND_GUTS] == 3 && F.club == CLUB_UNOPENED && pet_club_read()) {
		F.club = CLUB_READ;
		friends_save();
	}
}

/* Leaving mid-story keeps it for next time. Backing out of the
 * menu after reading the greeting counts as hearing it. */
static void finish_greeting(void) {
	if (!visit.asking || visit.scene != GREET) return;
	if (visit.who == FRIEND_GUTS) {
		if (F.news) { F.news = 0; remember(); }
		return;
	}
	/* (the reunion's story first, a job's news at the next hello) */
	uint8_t *stage = &F.project[visit.who], *news = &F.duty[visit.who].news;
	bool reunion = *stage >= DUTY_REUNION && *stage < DUTY_CAFE;
	if (reunion) *stage += DUTY_CAFE - DUTY_REUNION;
	else if (*news) *news = 0;
	else return;
	remember();
}

/* The Navi Log keeps who has been beaten at their own game. */
static void game_won(int who) {
	if (who == CAFE_BARISTA) {
		++visit.round[CAFE_BARISTA];
		achievement_earn(AC_COFFEE);
	} else if (who < FRIEND_COUNT && !(F.beaten >> who & 1)) {
		F.beaten |= (uint8_t)(1u << who);
		friends_save();
	}
}

void home_friends_frame(void) {
	if (!friends_invited()) return;
	cafe_radio_frame();
	if (!free_field()) return;
	if (visit.order) {
		visit.order = false;
		cafe_game_start(CAFE_BARISTA, visit.round[CAFE_BARISTA], visit.beat);
		return;
	}
	if (cafe_game_playing()) {
		int result = cafe_game_result();
		if (result) {
			cafe_game_end();
			if (result == WON) game_won(visit.who);
			if (result != WALK_AWAY) say(GAME_END, visit.who, result);
		}
		return;
	}
	finish_greeting();
	letters();
	for (int i = 0; i <= FRIEND_SEATS; ++i) {
		if (!flag_get(FRIEND_FLAG + i)) continue;
		clear_answers();
		if (visit.asking) {
			visit.asking = false;
			if (i < visit.count) answer(i);
		} else if (home_in_cafe()) {
			if (!i) say(COUNTER, 0, 0);
			else meet(friend_seated(i - 1));
		} else if (!home_in_hp() && !home_in_den()) town_event(i);
		return;
	}
	visit.asking = false;
	if (home_in_washroom()) {
		if (abs(bn6_player_x() - WASH_START_X) <= 16 && bn6_player_y() >= WASH_EXIT_Y - 12) through_door(false);
		return;
	}
	if ((home_in_hp() && hp_cafe_pad(bn6_player_x(), bn6_player_y(), false)) ||
	    (home_in_cafe() && hp_cafe_pad(bn6_player_x(), bn6_player_y(), true))) emu_warp_link(LANHP_CAFE_WARP);
}

static bool wash(enum FriendScene scene) {
	if (!say(scene, 0, 0)) return false;
	visit.washed |= scene == WASH_LEFT ? 1 : 2;
	if (visit.washed == 3) achievement_earn(AC_HANDS);
	return true;
}

bool home_friends_check(void) {
	if (cafe_game_playing() || !home_in_cafe()) return false;
	int x = bn6_player_x(), y = bn6_player_y();
	if (home_in_washroom()) {
		if (abs(x - WASH_START_X) <= 16 && y >= WASH_EXIT_Y - 20) return through_door(false);
		if (y > WASH_FIXTURE_Y + 40) return false;
		if (abs(x - WASH_LEFT_X) <= 16) return wash(WASH_LEFT);
		if (abs(x - WASH_RIGHT_X) <= 16) return wash(WASH_RIGHT);
		return false;
	}
	if (abs(x - CAFE_DOOR_X) <= 16 && y <= CAFE_DOOR_Y + 36) return through_door(true);
	if (abs(x - CAFE_HOST_X) <= 30 && y > CAFE_HOST_Y && y <= 0)
		return say(COUNTER, 0, 0);
	return cafe_books_check(x, y);
}

uint32_t home_cafe_keys(uint32_t keys, bool l, bool r) {
	if (cafe_game_playing()) return 0;
	if (!free_field()) return keys;
	if (home_in_washroom()) {
		if (r) through_door(false);
		else if (l) say(WASH_HINT, 0, 0);
	} else if (r) emu_warp_link(LANHP_CAFE_WARP);
	else if (l) say(EXIT_HINT, 0, 0);
	return keys & ~(KEY_L | KEY_R);
}

void home_friends_describe(FILE *f) {
	if (!D.town || !friends_invited()) return;
	fprintf(f, "friends walk %u visits %u seat %u next %u party %u\n", F.walk, F.visits, F.seat, F.invited, F.party);
	fprintf(f, "club %u\n", F.club);
	if (!home_in_cafe()) return;
	cafe_game_describe(f);
	fprintf(f, "requestsong %u playing %d\n", F.song, cafe_radio_playing());
	fprintf(f, "table %d %d %d\n", friend_seated(0), friend_seated(1), friend_seated(2));
	for (int i = 0; i < FRIEND_COUNT; ++i) if (friend_known(i))
		fprintf(f, "friend%d habit %u close %u project %u\n", i, F.habit[i], F.close[i], F.project[i]);
}
