/* The meeting places on either side of Lan's PC. A native NPC or
 * scenery check hands a conversation to the director with one flag. */
#ifndef CW_FRIENDS_H
#define CW_FRIENDS_H

#include <stdbool.h>
#include "mapslot.h"
#include "text.h"

enum { FRIEND_ROLL, FRIEND_GUTS, FRIEND_GLIDE, FRIEND_MICK, FRIEND_TAB, FRIEND_COUNT };
enum { FRIEND_BUS, FRIEND_BIRD, FRIEND_SCHOOL, FRIEND_SHOP };
enum { FRIEND_CLUB = 1, FRIEND_STORE = 2 };
enum { FRIEND_FLAG = 0x14FC, FRIEND_SEATS = 3 };
/* Reading the mail is optional. The two replies match the choices at
 * Dex's desk. */
enum { CLUB_UNOPENED, CLUB_CHALLENGE, CLUB_PARTNERS, CLUB_READ };

/* GutsMan's project continues after the usual two homecomings.
 * Front/back remember the group MegaMan took. The next pair
 * remembers the same choice after GutsMan waited at the turn. */
enum { CLUB_BRIEFED = 3, CLUB_FRONT, CLUB_BACK, CLUB_HOME, CLUB_HOME_BACK };

/* The other four projects keep the reply (0 or 1) beside each
 * milestone. Values 0..2 still belong to ordinary homecomings. */
enum { DUTY_CHOICE = 3, DUTY_REUNION = 5, DUTY_CAFE = 7 };

/* How the last dive with somebody to bring back ended. GutsMan
 * remembers it for his next hello, and at the cafe while `news` waits. */
enum { NO_RESCUE, HOME_SAFE, SENT_BACK, WALKED_BY };

/* The Navis who get lost, in turn (src/director/patrol_lines.c) */
enum { LOST_NAVIS = 12 };

/* ... and how the last job with one of the other four ended */
enum { DUTY_NEVER, DUTY_WELL, DUTY_SHORT, DUTY_PAST };

/* What each of them keeps of the jobs (src/director/duty.h). `own` is
 * that job's to use, zero on a file from before it. */
typedef struct {
	uint8_t times, last;    /* how often it went well, how the last one ended */
	uint8_t news, word;     /* yet to tell at the cafe (as `last`), and for the operator to tell in town */
	uint8_t own[8];
	uint32_t layer;         /* where the last good one was counted: a reload counts it once */
} DutyMemory;

/* What they remember, in a file of its own beside the profile
 * (friends.sav, docs/engine/saves.md): it grows at its end alone. */
typedef struct {
	uint8_t walk, visits, invited, seat, turn, shared, told, party;
	uint8_t habit[FRIEND_COUNT], close[FRIEND_COUNT], first[FRIEND_COUNT], project[FRIEND_COUNT];
	uint8_t lost, version, follow, answer;
	uint8_t song, coffee, club;
	/* (appended: an older file reads them as zero) Navis brought home,
	 * how the last try ended, what GutsMan has yet to tell, and the
	 * layer the last one was counted on, so a reload counts it once */
	uint8_t rescues, rescued, news;
	uint32_t rescue_layer;
	/* (appended) Two pairs share the entrances of four floors. Who of a
	 * pair (1 or 2) came on the first of them last, who is on duty (the
	 * friend's number and one) and on which layer. `brought`: the Navi
	 * GutsMan got home last, and one */
	uint8_t early[2], on_duty, brought;
	uint32_t duty_layer;
	DutyMemory duty[FRIEND_COUNT];
	/* (appended) The Navi lost on this half of a trip (and one), who got
	 * through to them on the way (the friend's number and one), everybody
	 * who is home, a bit each, and the half `out` is about */
	uint8_t out, heard;
	uint16_t home;
	uint32_t out_trip;
	/* (appended) The Navi Log's Emblems of theirs, a bit each from
	 * AC_FRIENDS up, those read, and whose cafe game was won, a bit each */
	uint32_t emblems, emblems_seen;
	uint8_t beaten, spare[3];
} FriendProgress;
extern FriendProgress friendship;
/* Read with the profile. In the week's net none of them is met and nothing
 * of theirs is written; the Navi Log shows their pages there, too. */
void friends_load(void);
bool friends_enabled(void);
void friends_save(void);
void friends_result(int foe, int version, int result);

void friends_prepare(bool daytime, bool invited);
bool friends_invited(void);
bool friends_day(void);
bool friend_known(int who);
int friend_face(int who);
int friend_seated(int place);
bool friends_furnish(void);
bool friends_safe(int x, int y);
void friends_indoors(NpcList *npcs, int group, int number);
bool friends_bus(NpcList *npcs, int x, int y);
int friends_check(TextArchive *text, int k, const char *line);

#endif
